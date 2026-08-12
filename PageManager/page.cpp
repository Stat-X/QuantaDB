#include "headers/page.hpp"
#include <string>
#include "DiscManager/headers/disk_manager.hpp"

Page* _init_db_meta(std::string name);
Page* _init_db_objects_catalog();
Page* _init_free_page_register();


bool flag_is_on(FLAGS page_flags, FLAGS flag_to_check)
{
    return (page_flags & flag_to_check) != 0;
}

void set_flag(FLAGS flag_to_on, FLAGS& page_flags) 
{
    page_flags |= flag_to_on;
}

void clear_flag(FLAGS flag_to_ff, FLAGS& page_flags) 
{
    page_flags &= static_cast<FLAGS>(~flag_to_ff);
}


// bellow is creation of a page with info about objects of DB
// the format is:
// (Object Name : Object ID : Object Meta Page)
Page* _init_db_objects_catalog()  
{             
    Page* raw_page = new Page{};
    PageHeader* head = new PageHeader{};
    DBObjectsCatalogPageHeader* used_slots_bitmap = new DBObjectsCatalogPageHeader{};
    NameIdPage name_owner_pageID_arr[DB_OBJECTS_CATALOG_ARR_SIZE]{};

    head->id = CATALOG_DB_OBJECTS_ID; //this one is 2nd after META
    head->type = PageType::CatalogNameIdPage;
    head->owner_id = DEFAULT_DB_ID;
    head->next_page = NO_NEXT_PAGE_ID;
    head->flags = CATALOG_DB_OBJECTS_FLAGS;

    byte*  used_slots_bitmap_copy = reinterpret_cast<byte*>(used_slots_bitmap);
    byte*  name_owner_pageID_arr_copy = reinterpret_cast<byte*>(name_owner_pageID_arr);
    byte*  head_for_copy = reinterpret_cast<byte*>(head);

    constexpr size_t BYTES_TO_WRITE_FROM_HEAD = sizeof(PageHeader);
    constexpr size_t BYTES_TO_WRITE_FROM_DB_OBJECTS_CATALOG_ARR = sizeof(NameIdPage)*DB_OBJECTS_CATALOG_ARR_SIZE;
    constexpr size_t BYTES_TO_WRITE_FROM_SLOTS_BITMAP = sizeof(DBObjectsCatalogPageHeader);

    constexpr size_t SUM_BYTES_TO_WRITE = 
                    BYTES_TO_WRITE_FROM_HEAD + 
                    BYTES_TO_WRITE_FROM_DB_OBJECTS_CATALOG_ARR + 
                    BYTES_TO_WRITE_FROM_SLOTS_BITMAP;

    static_assert(SUM_BYTES_TO_WRITE <= PAGE_SIZE);

    size_t i = 0;

    for (size_t j = 0; i<BYTES_TO_WRITE_FROM_HEAD; i++, j++) {
        raw_page->page_bytes[i] = head_for_copy[j];
    }

    for (size_t j = 0; i<BYTES_TO_WRITE_FROM_HEAD + BYTES_TO_WRITE_FROM_SLOTS_BITMAP; i++, j++) {
        raw_page->page_bytes[i] = used_slots_bitmap_copy[j];
    }

    for (size_t j = 0; i < SUM_BYTES_TO_WRITE; i++, j++) {
        raw_page->page_bytes[i] = name_owner_pageID_arr_copy[j];
    }

    delete head;
    delete used_slots_bitmap;
    return raw_page;
    
}

Page* _init_db_meta(std::string name)
{
    Page* raw_page = new Page{};
    PageHeader* head = new PageHeader{};
    DBMetaInfo* db_meta = new DBMetaInfo{};


    head->id = DB_META_PAGE_ID;
    head->type = PageType::DB_Meta;
    head->owner_id = DEFAULT_DB_ID;
    head->next_page = NO_NEXT_PAGE_ID;
    head->flags = DB_META_PAGE_FLAGS;

    db_meta->data_base_id = DEFAULT_DB_ID;
    db_meta->db_objects_catalog_page = CATALOG_DB_OBJECTS_ID;
    db_meta->free_pages_register_page = FREE_PAGES_REGISTER_ID;
    db_meta->num_of_tables = INITIAL_NUM_OF_TABLES;
    db_meta->Pages_count = INITIAL_PAGE_COUNT;
    
    size_t i = 0;
    size_t limit = std::min(name.size(), MAX_NAME_SIZE-1);

    for (; i<limit; i++) {
        db_meta->name[i] = name.data()[i];
    }

    db_meta->name[i] = '\0';

    byte* head_for_copy = reinterpret_cast<byte*>(head);
    byte* db_meta_for_copy = reinterpret_cast<byte*>(db_meta);

    i = 0;

    size_t END_IDX_OF_FIRST_WRITE = sizeof(PageHeader);
    size_t END_IDX_OF_SECOND_WRITE = sizeof(PageHeader) + sizeof(DBMetaInfo);


    for (; i < END_IDX_OF_FIRST_WRITE; i++) {
        raw_page->page_bytes[i] = head_for_copy[i];
    }

    for (size_t j = 0; i < END_IDX_OF_SECOND_WRITE; i++, j++) {
        raw_page->page_bytes[i] = db_meta_for_copy[j];
    }

    delete head;
    delete db_meta;

    static_assert(sizeof(PageHeader) + sizeof(DBMetaInfo) <= PAGE_SIZE);
   
    return raw_page;
}