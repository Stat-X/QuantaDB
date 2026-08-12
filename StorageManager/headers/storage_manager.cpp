#include "storage_manager.hpp"
#include "PageManager\headers\page.hpp"
#include "DiscManager/headers/disk_manager.hpp"

extern  Page* _init_db_meta(std::string name);
extern  Page* _init_db_objects_catalog();
extern  Page* _init_free_page_register();

StorageManager::StorageManager() = default;

void StorageManager::init_db(const std::string name)
{   
    DiskManager dm;

    if (dm.file_exists(name)) {
        throw std::runtime_error("You cant create this DB, it already exists");
    } else 
        {   
            dm.create_empty_db_file(name);
            dm.open_db_file(name);
        }
    
    if (!dm) {
        throw std::runtime_error("Init DB failed. ´page.cpp´ -> row 43");
    }
    
    Page* db_meta = nullptr;
    Page* db_objects_catalog_page = nullptr;
    Page* db_free_page_register = nullptr;


    try
    {   
        db_meta = _init_db_meta(name);
        db_objects_catalog_page = _init_db_objects_catalog();
        db_free_page_register = _init_free_page_register();

        dm.write_page(DB_META_PAGE_ID, *db_meta);
        dm.write_page(CATALOG_DB_OBJECTS_ID, *db_objects_catalog_page);
        dm.write_page(FREE_PAGES_REGISTER_ID, *db_free_page_register);
    }
    catch(const std::exception& e)
    {
        delete db_meta;
        delete db_objects_catalog_page;
        delete db_free_page_register;
        throw std::runtime_error(
        std::string("Failed to write service pages in initialized DB: ") + e.what()
        );
    }
    
    delete db_meta;
    delete db_objects_catalog_page;
    delete db_free_page_register;

}

Page* _init_free_page_register() 
{
    Page* raw_page = new Page{};
    PageHeader* head = new PageHeader{};
    FreePagesRegister* free_page_register = new FreePagesRegister{};

    head->id = FREE_PAGES_REGISTER_ID;
    head->type = PageType::FreePagesRegister;
    head->owner_id = DEFAULT_DB_ID;
    head->next_page = NO_NEXT_PAGE_ID;
    head->flags = FREE_PAGES_REGISTER_FLAGS;


    constexpr size_t BYTES_TO_WRITE_FROM_HEAD = sizeof(PageHeader);
    constexpr size_t BYTES_TO_WRITE_FROM_FREE_PAGES_REG = sizeof(FreePagesRegister);
    
    constexpr size_t SUM_BYTES_TO_WRITE = 
                    BYTES_TO_WRITE_FROM_HEAD + 
                    BYTES_TO_WRITE_FROM_FREE_PAGES_REG;

    static_assert(SUM_BYTES_TO_WRITE <= PAGE_SIZE);

    byte*  head_for_copy = reinterpret_cast<byte*>(head);
    byte*  free_pages_reg_for_copy = reinterpret_cast<byte*>(free_page_register);

    size_t i = 0;

    for (size_t j = 0; i<BYTES_TO_WRITE_FROM_HEAD; i++, j++) {
        raw_page->page_bytes[i] = head_for_copy[j];
    }

    for (size_t j = 0; i<SUM_BYTES_TO_WRITE; i++, j++) {
        raw_page->page_bytes[i] = free_pages_reg_for_copy[j];
    }

    delete head;
    delete free_page_register;
    return raw_page;
}