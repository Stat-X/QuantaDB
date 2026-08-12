#ifndef QUANTADB_DISC_MANAGER_DISK_MANAGER_HPP
#define QUANTADB_DISC_MANAGER_DISK_MANAGER_HPP

#include <string>
#include <fstream>
#include "PageManager/headers/types.hpp"
#include "PageManager/headers/page.hpp"

class DiskManager {
    private:
        std::fstream cur_db_file;
        FLAGS flags{};

        /*
        FLAGS OF A DISK_MANGER_FILE
        -00000001 - OPENED
        -00000010 - READ_ONLY
        -00000100 - DIRTY
        -00001000 - ERROR
        -00010000 - RESERVED
        -00100000 - RESERVED
        -01000000 - RESERVED
        -10000000 - RESERVED
        */

        static constexpr FLAG OPENED = 1u;
        static constexpr FLAG READ_ONLY = 1u << 1;
        static constexpr FLAG DIRTY = 1u << 2;
        static constexpr FLAG ERROR = 1u << 3;

        
    public:
        explicit operator bool() const; 
        explicit DiskManager(const std::string& filename, bool read_only=false);
        DiskManager();
        //DiskManager(std::fstream& dbfile);
        ~DiskManager();
        void open_db_file(const std::string& filename, bool read_only=false);
        void write_page(PageID page_id, const Page& page);
        Page read_page(PageID page_id);
        bool file_exists(const std::string& name);
        void create_empty_db_file(const std::string& name);
        void close();

};



#endif