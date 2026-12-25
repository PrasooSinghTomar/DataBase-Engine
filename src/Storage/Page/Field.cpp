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
    this->size = 0;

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
*/

// [type, is_null, size, value].
void field::serialized_field(char *buffer)
{
    int offset(1);

    // Save is_null
    memcpy(buffer + offset, &this->is_null, sizeof(this->is_null));
    offset += sizeof(this->is_null);

    // Save size
    memcpy(buffer + offset, &this->size, sizeof(this->size));
    offset += sizeof(this->size);

    // Save the value
    switch (this->field_type)
    {
    case FieldType::TYPE_INT:
        buffer[0] = 'I';
        memcpy(buffer + offset, &this->VALUE_INT, sizeof(this->VALUE_INT));
        offset += sizeof(this->VALUE_INT);
        break;

    case FieldType::TYPE_BOOL:
        buffer[0] = 'B';
        memcpy(buffer + offset, &this->VALUE_BOOL, sizeof(this->VALUE_BOOL));
        offset += sizeof(this->VALUE_BOOL);
        break;

    case FieldType::TYPE_DOUBLE:
        buffer[0] = 'D';
        memcpy(buffer + offset, &this->VALUE_DOUBLE, sizeof(this->VALUE_DOUBLE));
        offset += sizeof(this->VALUE_DOUBLE);
        break;

    case FieldType::TYPE_STRING:
        buffer[0] = 'S';
        memcpy(buffer + offset, this->VALUE_STRING, size);
        buffer[offset + size] = '\0';
        offset += size;
        break;

    default:
        break;
    }
}

void field::deserialized_field(char *buffer)
{

    // fetch the type
    char type = buffer[0];
    int offset(1);

    // load is_null
    memcpy(&this->is_null, buffer + offset, sizeof(this->is_null));
    offset += sizeof(this->is_null);

    // load size
    memcpy(&this->size, buffer + offset, sizeof(this->size));
    offset += sizeof(this->size);

    // load the values
    //['I', 'B', 'S', 'D']
    switch (type)
    {
    case 'I':
        this->field_type = FieldType::TYPE_INT;
        memcpy(&this->VALUE_INT, buffer + offset, sizeof(this->VALUE_INT));
        break;

    case 'B':
        this->field_type = FieldType::TYPE_BOOL;
        memcpy(&this->VALUE_BOOL, buffer + offset, sizeof(this->VALUE_BOOL));
        break;

    case 'D':
        this->field_type = FieldType::TYPE_DOUBLE;
        memcpy(&this->VALUE_DOUBLE, buffer + offset, sizeof(this->VALUE_DOUBLE));
        break;

    case 'S':
    {
        this->field_type = FieldType::TYPE_STRING;
        char *str = new char[size + 1];
        memcpy(str, buffer + offset, size);
        str[size] = '\0';
        this->VALUE_STRING = str;
        break;
    }

    default:
        break;
    }
}

/*
int main()
{
    cout << "testing field int" << endl;
    {
        field f(FieldType::TYPE_INT, 9);

        cout << "field size : " << f.get_field_size() << endl;
        cout << "field value : " << f.get_value_int() << endl;

        f.print_field();
        cout << endl;
        cout << "serialization testing" << endl;

        char buffer[100];
        f.serialized_field(buffer);

        field new_field(FieldType::TYPE_INT);
        new_field.deserialized_field(buffer);

        new_field.print_field();
        cout << endl;
    }

    cout << "testing field double" << endl;
    {
        field f(FieldType::TYPE_DOUBLE, 9.1234);

        cout << "field size : " << f.get_field_size() << endl;
        cout << "field value : " << f.get_value_double() << endl;

        f.print_field();
        cout << endl;
        cout << "serialization testing" << endl;

        char buffer[100];
        f.serialized_field(buffer);

        field new_field(FieldType::TYPE_INT);
        new_field.deserialized_field(buffer);

        new_field.print_field();
        cout << endl;
    }

    cout << "testing field string" << endl;
    {
        field f(FieldType::TYPE_STRING, "ELFEEL");

        cout << "field size : " << f.get_field_size() << endl;
        cout << "field value : " << f.get_value_string() << endl;

        f.print_field();
        cout << endl;
        cout << "serialization testing" << endl;

        char buffer[100];
        f.serialized_field(buffer);

        field new_field(FieldType::TYPE_INT);
        new_field.deserialized_field(buffer);

        new_field.print_field();
        cout << endl;
    }
}
*/