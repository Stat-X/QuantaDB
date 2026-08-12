#ifndef QUANTADB_PAGE_HPP
#define QUANTADB_PAGE_HPP


#include "types.hpp"
#include <array>
#include <string>

constexpr size_t PAGE_SIZE                      = 4096;
constexpr size_t MAX_NAME_SIZE                  =   65;
constexpr OFFSET PAGE_META_OFFSET               =    0;
constexpr size_t TABLE_PAGES_CATALOG_ARR_SIZE   =  500;
constexpr OwnerID DEFAULT_DB_ID                 =  777;
constexpr int16_t INITIAL_NUM_OF_TABLES         =    0;
constexpr int32_t INITIAL_PAGE_COUNT            =    3;
constexpr FLAGS DB_META_PAGE_FLAGS              =    0;
constexpr FLAGS CATALOG_DB_OBJECTS_FLAGS        =    0;
constexpr FLAGS FREE_PAGES_REGISTER_FLAGS       =    0;
constexpr PageID NO_FREE_PAGE_IN_DB_IDENTIFIER  = 5691;
constexpr PageID NO_NEXT_PAGE_ID                = 3686;
constexpr PageID DB_META_PAGE_ID                =    0;
constexpr PageID CATALOG_DB_OBJECTS_ID          =    1;
constexpr PageID FREE_PAGES_REGISTER_ID         =    2;
/*
FLAGS OF A PAGE
-0000000000000001 - FREE
-0000000000000010 - DIRTY
-0000000000000100 - FRAGMENTED
-0000000000001000 - RESERVED
-0000000000010000 - RESERVED
-0000000000100000 - RESERVED
-0000000001000000 - RESERVED
-0000000010000000 - RESERVED
-0000000100000000 - RESERVED
*/

constexpr FLAG FREE_FLAG = 1u;
constexpr FLAG DIRTY_FLAG = 1u << 1;
constexpr FLAG FRAGMENTED_FLAG = 1u << 2;

enum class PageType : uint8_t {
    DB_Meta,
    CatalogNameIdPage,
    TableMeta,
    IndexMeta,
    TablePage,
    TablePagesCatalog,
    IndexPage,
    FreePagesRegister
};


struct NameIdPage {
    char name[MAX_NAME_SIZE];
    OwnerID id;
    PageID main_page_id;
};


struct PageHeader {
    PageID id;
    PageType type;
    OwnerID owner_id;
    PageID next_page;
    FLAGS flags;  
};

struct DBObjectsCatalogPageHeader {
    BitMap64 used_slots_bitmap; //64 bit are enough , because 57 element per page
};

struct DBMetaInfo {
    DataBaseID data_base_id;
    char magic[4] = {'Q', 'D', 'B', '1'};
    char name[MAX_NAME_SIZE];
    uint16_t num_of_tables;
    uint32_t Pages_count;
    PageID db_objects_catalog_page;
    PageID free_pages_register_page;
};

struct TableMetaInfo {
    TableID id;
    char name[MAX_NAME_SIZE];
    uint32_t num_of_rows;
    PageID first_page; 
    PageID last_page;
    uint16_t IndexCount;
    PageID PagesCatalog;
    uint32_t num_of_pages;
};

struct TablePageRecord {
    uint32_t PageOrderNum;
    PageID page_id;
};

struct TablePagesCatalog {
    std::array<TablePageRecord, TABLE_PAGES_CATALOG_ARR_SIZE> table_pages_catalog_arr{};
};

constexpr size_t DB_OBJECTS_CATALOG_ARR_SIZE =
            (PAGE_SIZE - sizeof(PageHeader) - sizeof(DBObjectsCatalogPageHeader)) /
                sizeof(NameIdPage);//Size of std::array<NameIdPage, NAME_OWNER_PAGE> for DB catalogs

constexpr size_t FREE_PAGES_REGISTER_ARR_SIZE =
    (PAGE_SIZE - sizeof(PageHeader) - sizeof(uint16_t)) / sizeof(PageID); //uint16_t is a field in struct FreePagesRegister

struct Page {
    std::array<byte, PAGE_SIZE> page_bytes{};
};

struct FreePagesRegister {
    uint16_t count;
    std::array<PageID, FREE_PAGES_REGISTER_ARR_SIZE> free_pages_ids{};
};

bool flag_is_on(FLAGS page_flags, FLAGS flag_to_check);
void set_flag(FLAGS flag_to_on, FLAGS& page_flags); 
void clear_flag(FLAGS flag_to_ff, FLAGS& page_flags); 
void write_page_header(Page&, PageHeader);
void init_db(std::string name);
PageHeader read_page_meta(Page&); 

#endif
