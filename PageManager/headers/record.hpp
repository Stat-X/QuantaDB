#ifndef QUANTADB_RECORD_HPP
#define QUANTADB_RECORD_HPP

#include "types.hpp"

struct Record {
    RID rid;
    PageID page_id;
    SlotID slot_id;
};

#endif
