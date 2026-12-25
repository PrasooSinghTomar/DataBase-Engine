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

void field::print_field()
{
    // 10      |true   |
    switch (this->field_type)
    {
    case FieldType::TYPE_INT:
        cout << left << setw(15) << this->VALUE_INT;
        break;
    case FieldType::TYPE_BOOL:
        cout << left << setw(15) << this->VALUE_BOOL;
        break;
    case FieldType::TYPE_DOUBLE:
        cout << left << setw(15) << this->VALUE_DOUBLE;
        break;
    case FieldType::TYPE_STRING:
        cout << left << setw(15) << this->VALUE_STRING;
        break;
    default:
        break;
    }

    cout << "|";
}

/*
int main()
{
    cout << "\nTesting Field int" << endl;
    {
        FieldType type = FieldType::TYPE_INT;
        int value_int = 9;

        field f(type, value_int);

        cout << "f Size: " << f.get_field_size() << endl;
        cout << "f val: " << f.get_value_int() << endl;

        assert(value_int == f.get_value_int());
        assert(sizeof(value_int) == f.get_field_size());

        f.print_field();
        cout << endl;
    }
    cout << "\nTesting Field double" << endl;
    {
        FieldType type = FieldType::TYPE_DOUBLE;
        double value_double = 9.1234;

        field f(type, value_double);

        cout << "f Size: " << f.get_field_size() << endl;
        cout << "f val: " << f.get_value_double() << endl;

        assert(value_double == f.get_value_double());
        assert(sizeof(value_double) == f.get_field_size());

        f.print_field();
        cout << endl;
    }
    cout << "\nTesting Field String" << endl;
    {
        FieldType type = FieldType::TYPE_STRING;
        const char *value_string = "ELFEEL";

        field f(type, value_string);

        cout << "f Size: " << f.get_field_size() << endl;
        cout << "f val: " << f.get_value_string() << endl;

        assert(value_string == f.get_value_string());
        assert(strlen(value_string) == f.get_field_size());

        f.print_field();
        cout << endl;
    }
}
*/