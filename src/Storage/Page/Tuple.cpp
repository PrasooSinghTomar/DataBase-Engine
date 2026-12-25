#include "Storage/Page/Tuple.h"

Tuple::Tuple(vector<field> fields) : is_deleted(false), size(0)
{
    // Loop over the field then push our vector
    for (auto &f : fields)
    {
        this->Fields.push_back(f);
        this->size += f.get_field_size();
    }
}

bool Tuple::get_is_deleted()
{
    return this->is_deleted;
}
int Tuple::get_tuple_size()
{
    return this->size;
}
vector<field> Tuple::get_Tuple_field()
{
    return this->Fields;
}

void Tuple::print_tuple(){
    cout << "------------------" << endl;
    cout << (this->is_deleted ? "DELETED" : "FOUND") <<endl;

    // Print each field 
    for(auto& f : Fields){
        f.print_field();
    }

    cout << endl << "------------------" << endl;
}

void Tuple::mark_as_deleted(){
    this->is_deleted = true;
}

/*  // Tuple is just a vector of fields
    vector<field> Fields;

    // Meta data
    bool is_deleted;
    int size;
*/
void Tuple::serialized_tuple(char* buffer){
    int offset(0);
    
    //serialize is_deleted
    memcpy(buffer+offset, &this->is_deleted, sizeof(is_deleted));
    offset += sizeof(is_deleted);

    //serialize size
    memcpy(buffer+offset, &this->size, sizeof(size));
    offset += sizeof(size);

    //serialize Fields
    for(auto& f : Fields){
        f.serialized_field(buffer+offset);
    }
}

int main()
{
    vector<field> fields;

    {
        FieldType type = FieldType::TYPE_INT;
        int value_int = 9;

        field f(type, value_int);
        fields.push_back(f);

        {
            FieldType type = FieldType::TYPE_DOUBLE;
            double value_double = 9.1234;

            field f(type, value_double);
            fields.push_back(f);
        }
        {
            FieldType type = FieldType::TYPE_STRING;
            const char *value_string = "ELFEEL";

            field f(type, value_string);
            fields.push_back(f);
        }

        // Create the tuple:
        Tuple tuple(fields);
        cout << "Tuple Size: " << tuple.get_tuple_size() << endl;
        cout << "Is deleted: " << tuple.get_is_deleted() << endl;

        tuple.print_tuple();
        tuple.mark_as_deleted();
        tuple.print_tuple();
    }
}