#ifndef QUANTADB_SLOT_HPP
#define QUANTADB_SLOT_HPP

#include "types.hpp"

struct Slot {
    SlotID slot_id;
    OFFSET offset;
    RowSize row_size;
    bool free;
};

#endif
