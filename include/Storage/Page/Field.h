#pragma once // A preprocessor directive in C and C++ that ensures a header file is included only once during a single compilation

#include <iostream>
#include <cstring>
#include <cassert>
#include "iomanip"
#include "cstring"

using namespace std;

enum class FieldType
{
    TYPE_INT,
    TYPE_DOUBLE,
    TYPE_BOOL,
    TYPE_STRING
};

class field
{

private:
    // Field type : int, double, string, bool
    FieldType field_type;
    // Field value :
    union
    {
        int VALUE_INT;
        bool VALUE_BOOL;
        double VALUE_DOUBLE;
        const char *VALUE_STRING;
    };
    // Meta data :
    bool is_null; // just a flag for NULL

    // Size of the field
    int size;

public:
    // constructors
    // field(fieldtype type, datatype value);
    field(FieldType type, int value);
    field(FieldType type, double value);
    field(FieldType type, bool value);
    field(FieldType type, const char *value);

    field(FieldType type); // this is when there is no value available and this will acitvate the null flag

    // Getters

    FieldType get_field_type();
    int get_field_size();
    bool get_is_null();

    int get_value_int();
    bool get_value_bool();
    string get_value_string();
    double get_value_double();

    void print_field();

    void serialized_field(char *buffer);
    void deserialized_field(char *buffer);
};