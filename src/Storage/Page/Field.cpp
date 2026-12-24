#include "Storage/Page/Field.h"

field::field(FieldType type, int value)
{

    this->field_type = FieldType(type);
    this->VALUE_INT = value;
    this->size = sizeof(value);
    this->is_null = false;
}

field::field(FieldType type, double value)
{

    this->field_type = FieldType(type);
    this->VALUE_DOUBLE = value;
    this->size = sizeof(value);
    this->is_null = false;
}

field::field(FieldType type, bool value)
{

    this->field_type = FieldType(type);
    this->VALUE_BOOL = value;
    this->size = sizeof(value);
    this->is_null = false;
}

field::field(FieldType type, const char *value)
{

    this->field_type = FieldType(type);
    this->size = strlen(value);
    // value : "elfeel" + "/0"
    this->VALUE_STRING = new char[size + 1];
    strcpy((char *)this->VALUE_STRING, value);
    this->is_null = false;
}

field::field(FieldType type)
{

    this->field_type = type;
    this->is_null = true;

    this->VALUE_BOOL = false;
    this->VALUE_INT = 0;
    this->VALUE_DOUBLE = 0.0;
    this->VALUE_STRING = "";
}

string get_type_as_string(FieldType type)
{
    switch (type)
    {
    case FieldType::TYPE_BOOL:
        return "TYPE_BOOL";

    case FieldType::TYPE_INT:
        return "TYPE_INT";

    case FieldType::TYPE_DOUBLE:
        return "TYPE_DOUBLE";

    case FieldType::TYPE_STRING:
        return "TYPE_STRING";

    default:
        return "NULL";
    }
}

FieldType field::get_field_type()
{
    // COnvert the type into a string
    return this->field_type;
}

int field::get_field_size()
{
    return this->size;
}
bool field::get_is_null()
{
    return this->is_null;
}

int field::get_value_int()
{
    return this->VALUE_INT;
}

bool field::get_value_bool()
{
    return this->VALUE_BOOL;
}

double field::get_value_double()
{
    return this->VALUE_DOUBLE;
}

string field::get_value_string()
{
    return string{this->VALUE_STRING};
}

int main()
{

    {
        FieldType type = FieldType::TYPE_INT;
        int value_int = 9;

        field f(type, value_int);

        cout << "f Size: " << f.get_field_size() << endl;
        cout << "f val: " << f.get_value_int() << endl;
    }
}