#ifndef QUANTADB_STORAGE_HPP
#define QUANTADB_STORAGE_HPP

#include <string>

class StorageManager
{
    private:
    public:
        StorageManager();
        void init_db(const std::string name);

};

#endif