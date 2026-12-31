#pragma once

#define BUFFER_SIZE 100

#include <unordered_map>
#include <vector>
#include "Storage/Disk/Disk_Manager.h"
using namespace std;

class BufferPoolManager
{
private:
    DiskManager *disk_manager;
    // Frames array:
    char *frames[BUFFER_SIZE];
    // pages_table : page_id -> frame_id
    unordered_map<int, size_t> pages_table;
    // is_dirty pages
    bool is_dirty[BUFFER_SIZE];
    // track free frame ids
    vector<int> free_frames_ids;
    // map frame_id -> page_id
    int pages_ids[BUFFER_SIZE];
    // Pin counter Array
    int pin_counter[BUFFER_SIZE];

public:
    BufferPoolManager(DiskManager *dm);

    //Crud:
    char* fetchPage(int page_id);
    int newPage();
    void deletePage(int page_id);
};
