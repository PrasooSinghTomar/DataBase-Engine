#pragma once

#include "Field.h"
#include <vector>

class Tuple
{
private:
    // Tuple is just a vector of fields
    vector<field> Fields;

    // Meta data
    bool is_deleted;
    int size;

public:
    // constructor
    Tuple(vector<field> Fields);

    // getters
    bool get_is_deleted();
    int get_tuple_size();
    vector<field> get_Tuple_field();

    void print_tuple();

    void mark_as_deleted();

    void serialized_tuple(char *buffer);
};