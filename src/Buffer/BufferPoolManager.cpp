#include "Buffer/BufferPoolManager.h"

BufferPoolManager::BufferPoolManager(DiskManager *dm)
{

    this->disk_manager = dm;

    for (int frame_id{}; frame_id < BUFFER_SIZE; frame_id++)
    {

        // for each frame, allocate a new empty frame on the heap
        this->frames[frame_id] = new char[PAGE_SIZE];
        this->is_dirty[frame_id] = false;
        this->free_frames_ids.push_back(frame_id);
        this->pages_ids[frame_id] = -1;
        this->pin_counter[frame_id] = 0;
    }
}

char *BufferPoolManager::fetchPage(int page_id)
{
    if (page_id == -1)
    {
        throw runtime_error("Page id is -1");
    }

    int frame_id(-1);
    // Check pages_table
    // if found -> return it
    if (pages_table.find(page_id) != pages_table.end())
    {
        int frame_id = pages_table[page_id];
        // Fetch your frames:
        char *frame = frames[frame_id];

        if (frame == nullptr)
        {
            throw runtime_error("This frame is Null");
        }
        return frame;
    }

    cout << "Page is not found in pages_table -> lets fetch it from the Disk" << endl;

    // if not found on the pages_table
    // then we have to fetch it from the hard disk:
    // if we have empty space for the extra page
    // then just use it and fetch it
    // if no space
    // then we evict the page -> then replace it with new page

    // Check if we have space:
    if (free_frames_ids.empty() == true)
    {
        // we have to evict the page:
        // LRU(soon we do), CLOCK
        // Stupid option for now
        frame_id = BUFFER_SIZE - 1;

        // fetch this frame and check if its dirty or not
        int old_page_id = pages_ids[frame_id];
        if (is_dirty[frame_id] == true)
        {
            // Write it to the harddisk
            char *old_page_data = frames[frame_id];
            this->disk_manager->write_page(old_page_id, old_page_data);
        }
        // Remove it from the pages_table
        pages_table.erase(old_page_id);
    }
    // if we have empty frames -> then just use one of them
    else
    {
        frame_id = free_frames_ids.back();
        free_frames_ids.pop_back();
    }

    // We have a free frame that we can use:
    // then read your frame from the hard disk into this frame
    char *buffer = frames[frame_id];
    this->disk_manager->read_page(page_id, buffer);

    // Then update your meta data:
    pages_ids[frame_id] = page_id;
    is_dirty[frame_id] = false;
    pages_table[page_id] = frame_id;

    // Then return the result:
    return buffer;
}

int BufferPoolManager::newPage()
{
    int frame_id(-1);
    // Check for free Frames:
    if (free_frames_ids.empty() == true)
    {
        // We have to evict a page
        // Stupid option for now
        frame_id = BUFFER_SIZE - 1;

        // Fetch the evicted frame -> then check if its dirty
        int old_page_id = pages_ids[frame_id];

        // Write back to the hard disk if dirty
        if (is_dirty[frame_id] == true)
        {
            char *old_page_data = frames[frame_id];
            this->disk_manager->write_page(old_page_id, old_page_data);
        }
        this->pages_table.erase(old_page_id);
    }
    else
    {
        frame_id = free_frames_ids.back();
        free_frames_ids.pop_back();
    }

    // Now we have a free frame, ready to store a new page
    // ask the disk_manager to allocate us a new page
    int new_page_offset = this->disk_manager->allocate_page();
    int new_page_id = new_page_offset / PAGE_SIZE;

    // Read it into our free frame
    this->disk_manager->read_page(new_page_id, frames[frame_id]);

    // Update the tables;
    pages_ids[frame_id] = new_page_id;
    pages_table[new_page_id] = frame_id;
    is_dirty[frame_id] = false;

    return new_page_id;
}

void BufferPoolManager::deletePage(int page_id)
{
    // check for the page in the pages_table:
    if (this->pages_table.find(page_id) != pages_table.end())
    {
        int frame_id = pages_table[page_id];
        // check if dirty before removing it
        if (is_dirty[frame_id] == true)
        {
            this->disk_manager->write_page(page_id, frames[frame_id]);
        }

        // Then we update our memory
        pages_table.erase(page_id);
        pages_ids[frame_id] = -1;
        is_dirty[frame_id] = false;
        free_frames_ids.push_back(page_id);
    }
}

int main()
{
    const string file_name = "DB_bin";
    DiskManager *dm = new DiskManager(file_name);

    {
        vector<Field> fields;

        {
            FieldType type = FieldType::TYPE_INT;
            int value = 9;

            Field f(type, value);

            fields.push_back(f);
        }
        {
            FieldType type = FieldType::TYPE_DOUBLE;
            double value = 9.1234;

            Field f(type, value);
            fields.push_back(f);
        }
        {
            FieldType type = FieldType::TYPE_STRING;
            const char *value = "ELFEEL";

            Field f(type, value);
            fields.push_back(f);
        }

        // create the tuple :
        Tuple tuple(fields);

        int page_id = 5;
        Page page(page_id);

        page.insert_tuple(tuple);
        page.insert_tuple(tuple);
        page.insert_tuple(tuple);
        page.insert_tuple(tuple);
        page.insert_tuple(tuple);

        cout << "Testing Writing page to the file" << endl;
        {
            dm->write_page(page_id, page.getData());
            dm->write_page(page_id + 1, page.getData());
            cout << "Number of pages in the file: " << dm->get_num_of_pages() << endl;

            cout << "Pages IDs: " << endl;
            for (auto &page_id : dm->get_all_pages_ids())
            {
                cout << page_id << " ";
            }
            cout << endl;
        }
        BufferPoolManager *BPM = new BufferPoolManager(dm);
        cout << "Testing Buffer Pool Manager" << endl;
        cout << "Testing Fetch Page from the Buffer Pool Manager" << endl;
        {
            char *buffer = BPM->fetchPage(page_id);

            PageHeader *header = reinterpret_cast<PageHeader *>(buffer);
            cout << "Number of Tuples: " << header->num_of_tuples << endl;

            assert(header->num_of_tuples == 5);
        }

        cout << "Testing new page from Buffer Pool Manager" << endl;

        {
            int new_page_id = BPM->newPage();
            // read it
            char *buffer = BPM->fetchPage(new_page_id);
            PageHeader *header = reinterpret_cast<PageHeader *>(buffer);

            cout << header->page_id << endl;

            assert(header->page_id == new_page_id);
        }

        cout << "Testing delete page from the Buffer Pool Manager" << endl;
        {
            // create a new page -> then delete it
            int new_page_id = BPM->newPage();
            BPM->deletePage(new_page_id);
            char *buffer = BPM->fetchPage(new_page_id);
        }
    }
}