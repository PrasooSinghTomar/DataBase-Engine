#include "Storage/Page/Page.h"

Page::Page(int page_id)
{
    // clear this page
    memset(data, 0, PAGE_SIZE);

    // Initialize our header
    PageHeader *header = reinterpret_cast<PageHeader *>(data);

    header->page_id = page_id;
    header->num_of_deleted_tuples = 0;
    header->num_of_tuples = 0;
    header->offset_pointer = PAGE_SIZE;
}

int Page::get_page_id()
{
    PageHeader *header = reinterpret_cast<PageHeader *>(data);
    return header->page_id;
}

int Page::insert_tuple(Tuple tuple)
{

    // Check if there is enough space
    int tuple_size = tuple.get_tuple_size();

    PageHeader *header = reinterpret_cast<PageHeader *>(data);

    if (header == nullptr)
    {
        throw runtime_error("Header is a Nullptr");
    }

    int num_of_slots = header->num_of_tuples;
    int slot_size = sizeof(slot);
    int free_space = header->offset_pointer - (sizeof(PageHeader) + slot_size * num_of_slots);

    // Check for Space against new tuple
    if (free_space < (tuple_size + slot_size))
    {
        cout << "Not enough space in the Page..." << header->page_id << endl;
    }
    // Else there is space to insert our tuple

    // Serialize the tuple first

    // Create a slot that points at this tuple
}

/*
int main()
{

    {
        Page page(5);
        cout << "Page Id: " << page.get_page_id();
        assert(5 == page.get_page_id());
    }
}
*/