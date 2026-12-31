#include "Storage/Disk/Disk_Manager.h"
#include <filesystem>

DiskManager::DiskManager(const string file_name)
{
    this->file_name = file_name;

    // Try to open this file in Read/Write Mode
    this->DB_file.open(file_name, ios::binary | ios::in | ios::out);

    // If the file does not exist
    // Create new one and Open it
    if (DB_file.is_open() == false)
    {
        this->DB_file.open(file_name, ios::binary | ios::trunc | ios::in | ios::out);

        // Then resize the file
        int new_size = capacity * PAGE_SIZE;
        filesystem::resize_file(file_name, new_size);

        cout << "New File is created: " << endl;
        this->save_dm();
    }
    else
    {
        this->load_dm();
        cout << "This File is opened Successfully: " << endl;
    }
}

void DiskManager::write_page(int page_id, char *data)
{

    size_t offset(0);
    // Check if the Page is in page Directory
    if (this->pages_dir.find(page_id) != pages_dir.end())
    {
        offset = pages_dir[page_id];
    }
    else
    {
        // if the Page is not in page Directory
        // allocate new one

        offset = allocate_page();
    }

    // Move the write pointer to the offset
    DB_file.seekp(offset);
    DB_file.write(data, PAGE_SIZE);

    // then Update our Page Directory
    this->pages_dir[page_id] = offset;

    // Flush to the disk
    DB_file.flush();
}

void DiskManager::delete_page(int page_id)
{
    // Check the Pages Directory
    if (this->pages_dir.find(page_id) == pages_dir.end())
    {
        cout << "This Page is not found" << endl;
        return;
    }

    // Soft Delete
    size_t offset = pages_dir[page_id];
    this->deleted_pages.push_back(offset);

    // Remove it from the pages directory
    pages_dir.erase(page_id);

    cout << "Page is Deleted" << endl;
}

void DiskManager::resizefile()
{

    // increase the Capacity
    this->capacity *= 2;
    int new_size = this->capacity * PAGE_SIZE;
    filesystem::resize_file(file_name, new_size);
}

void DiskManager::read_page(int page_id, char *data)
{

    // Check the Pages Directory
    if (this->pages_dir.find(page_id) == pages_dir.end())
    {
        cout << "This Page is not found" << endl;
        return;
    }

    // If found:
    size_t offset = pages_dir[page_id];
    DB_file.seekg(offset, ios::beg);

    if (DB_file.fail())
    {
        throw runtime_error("Failed to move the Pointer: ");
    }

    DB_file.read(data, PAGE_SIZE);

    if (DB_file.fail())
    {
        throw runtime_error("Failed to read the data: ");
    }
}

size_t DiskManager::allocate_page()
{

    // Check for the Deleted Pages first
    if (deleted_pages.empty() == false)
    {
        size_t last_offset = deleted_pages.back();
        deleted_pages.pop_back();

        return last_offset;
    }

    // Check if there is enough space in the file:
    //  if not -> then  we reize
    if (this->pages_dir.size() + 1 >= this->capacity)
    {
        resizefile();
    }

    // Calculate the Page id
    // Create a new page with this Page id
    int page_id = this->pages_dir.size() + 1;
    Page *new_page = new Page(page_id);
    cout << page_id << endl;

    // Then write it on the disk
    size_t offset = page_id * PAGE_SIZE;

    DB_file.seekp(offset);
    DB_file.write(new_page->getData(), PAGE_SIZE);
    DB_file.flush();

    pages_dir[page_id] = offset;

    delete new_page;

    return offset;
}

int DiskManager::get_num_of_pages()
{
    return this->pages_dir.size();
}

vector<int> DiskManager::get_all_pages_ids()
{

    vector<int> res;
    for (auto &[page_id, offset] : this->pages_dir)
    {
        res.push_back(page_id);
    }
    return res;
}
void DiskManager::save_dm()
{
    cout << "Saving MetaData" << endl;

    int offset(0);
    char buffer[PAGE_SIZE];
    memset(buffer, 0, PAGE_SIZE);

    // Save Page Capacity
    memcpy(buffer + offset, &capacity, sizeof(capacity));
    offset += sizeof(capacity);

    // Save file_name
    int file_name_size = this->file_name.size();
    memcpy(buffer + offset, &file_name_size, sizeof(file_name_size));
    offset += sizeof(file_name_size);

    memcpy(buffer + offset, file_name.c_str(), file_name_size);
    offset += file_name_size;

    // Save pages Directory
    int pages_dir_size = this->pages_dir.size();
    memcpy(buffer + offset, &pages_dir_size, sizeof(pages_dir_size));
    offset += sizeof(pages_dir_size);

    for (auto &[page_id, off] : this->pages_dir)
    {

        DirEntry entry = {page_id, off};
        memcpy(buffer + offset, &entry, sizeof(entry));
        offset += sizeof(entry);
    }

    int deleted_pages_size = this->deleted_pages.size();
    memcpy(buffer + offset, &deleted_pages_size, sizeof(deleted_pages_size));
    offset += sizeof(deleted_pages_size);

    // Save Deleted Page
    for (size_t off : deleted_pages)
    {
        memcpy(buffer + offset, &off, sizeof(off));
        offset += sizeof(off);
    }

    // Write into the disk
    DB_file.clear();
    DB_file.seekp(0, ios::beg);
    DB_file.write(buffer, PAGE_SIZE);

    // Flush to the disk
    DB_file.flush();
}

void DiskManager::load_dm()
{
    cout << "Loading the MetaData of the file " << endl;

    // Read the first_page in the file into the buffer
    char buffer[PAGE_SIZE];

    DB_file.clear();
    DB_file.seekg(0, ios::beg);
    DB_file.read(buffer, PAGE_SIZE);

    int offset(0);

    // Load Page Capacity
    memcpy(&capacity, buffer + offset, sizeof(capacity));
    offset += sizeof(capacity);

    cout << this->capacity << endl;

    // Load file_name
    int file_name_size;
    memcpy(&file_name_size, buffer + offset, sizeof(file_name_size));
    offset += sizeof(file_name_size);

    file_name.assign(buffer + offset, file_name_size);
    offset += file_name_size;

    cout << this->file_name << endl;

    // Load pages Directory
    int pages_dir_size;
    memcpy(&pages_dir_size, buffer + offset, sizeof(pages_dir_size));
    offset += sizeof(pages_dir_size);

    this->pages_dir.clear();
    for (int i = 0; i < pages_dir_size; i++)
    {
        DirEntry entry;
        memcpy(&entry, buffer + offset, sizeof(entry));
        offset += sizeof(entry);

        // Update pages_dir
        pages_dir[entry.page_id] = entry.offset;
    }

    // Load deleted Pages
    int deleted_pages_size;
    memcpy(&deleted_pages_size, buffer + offset, sizeof(deleted_pages_size));
    offset += sizeof(deleted_pages_size);

    this->deleted_pages.clear();

    for (int i = 0; i < deleted_pages_size; i++)
    {
        size_t off;
        memcpy(&off, buffer + offset, sizeof(off));
        offset += sizeof(off);

        // Update Deleted Pages
        this->deleted_pages.push_back(off);
    }
}

/*
int main()
{
    // Test file Creation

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

        cout << "Testing Read page from the file" << endl;
        {
            char *dummy_buffer = new char[PAGE_SIZE];
            dm->read_page(page_id, dummy_buffer);

            PageHeader *header = reinterpret_cast<PageHeader *>(dummy_buffer);
            cout << "Number of Tuples: " << header->num_of_tuples << endl;

            assert(header->num_of_tuples == 5);
        }

        cout << "Testing Delete page from the file" << endl;
        {
            dm->delete_page(page_id);
            char *dummy_buffer = new char[PAGE_SIZE];
            dm->read_page(page_id, dummy_buffer);
        }
    }
}
*/