#include "headers/disk_manager.hpp"
#include <fstream>
#include <array>
#include <stdexcept>


extern bool flag_is_on(FLAGS page_flags, FLAGS flag_to_check);
extern void set_flag(FLAGS flag_to_on, FLAGS& page_flags);
extern void clear_flag(FLAGS flag_to_ff, FLAGS& page_flags);

DiskManager::DiskManager() = default; 

DiskManager::DiskManager(const std::string& filename, bool read_only)
{
    open_db_file(filename, read_only);
};

DiskManager::~DiskManager() 
{
    if (this->cur_db_file.is_open()) {
        this->cur_db_file.close();
    }
}

DiskManager::operator bool() const {
    if (!flag_is_on(this->flags, OPENED)) {
        return false;
    }

    if (flag_is_on(this->flags, ERROR)) {
        return false;
    }

    return true;
}


void DiskManager::write_page(PageID page_id, const Page& page)
{
    if (!(*this)) {
        set_flag(ERROR, this->flags);
        throw std::runtime_error("You can't write to this file. ´disc_manager.cpp´ row 42");
    }

    if (flag_is_on(this->flags, READ_ONLY)) {
        set_flag(ERROR, this->flags);
        throw std::runtime_error("You can't write to this file. ´disc_manager.cpp´ row 46");
    }

    OFFSET offset = page_id * PAGE_SIZE;
    this->cur_db_file.seekp(offset, std::ios::beg);

    if (!this->cur_db_file) {
        set_flag(ERROR, this->flags);
        throw std::runtime_error("With db.seekp is a problem. ´disk_manager.cpp´ row 54");
    }
    
    this->cur_db_file.write(page.page_bytes.data(), PAGE_SIZE);

    if (!this->cur_db_file) {
        set_flag(ERROR, this->flags);
        throw std::runtime_error("With writing to file is a problem. ´disk_manager.cpp´ row 61");
    }

}


Page DiskManager::read_page(PageID page_id)
{
    if ((*this)) {
        Page page_from_db;
        OFFSET offset = page_id * PAGE_SIZE;
        this->cur_db_file.seekg(offset, std::ios::beg);
        if (!(this->cur_db_file)) {
            set_flag(ERROR, this->flags);
            throw std::runtime_error("There is a problem with reading of the file. ´disk_manager.cpp´ row 75");
        } 
        this->cur_db_file.read(page_from_db.page_bytes.data(), PAGE_SIZE);
        if (!(this->cur_db_file)) {
            set_flag(ERROR, this->flags);
            throw std::runtime_error("There is a problem with reading of the file. ´disk_manager.cpp´ row 80");
        } else {return page_from_db;}
    }
    throw std::runtime_error("The file is not opened for reading -> ´disk_manager.cpp´ row 83");
}

void DiskManager::open_db_file(const std::string& filename, bool read_only) 
{
    this->close();
    std::ios::openmode mode = std::ios::in | std::ios::binary;
    
    if (read_only) {
        set_flag(READ_ONLY, this->flags);
    } else {
        clear_flag(READ_ONLY, this->flags);
        mode |= std::ios::out;
    }

    cur_db_file.open(filename, mode);

    if (!cur_db_file.is_open()) {
        set_flag(ERROR, this->flags);
        clear_flag(OPENED, this->flags);
        clear_flag(READ_ONLY, this->flags);
        throw std::runtime_error("failed to open database file. ´disc_manager.cpp, row 104´");
    }

    set_flag(OPENED, this->flags);
    clear_flag(ERROR, this->flags);

}


void DiskManager::close()
{
    if (cur_db_file.is_open()) {
        cur_db_file.close();
    }

    clear_flag(OPENED, this->flags);
    clear_flag(ERROR, this->flags);
    this->cur_db_file.clear();
}

void DiskManager::create_empty_db_file(const std::string& name)
{
    std::ofstream file(name, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Creation of db file failed! ´disk_manager.cpp´ row 128");
    }
    file.close();
}

bool DiskManager::file_exists(const std::string& name)
{
    std::ifstream file(name, std::ios::binary);
    return file.is_open();
}

