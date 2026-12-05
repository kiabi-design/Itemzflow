#pragma once

/*
 * ItemExtraData - kept in its own header so GLES2_common.h stays light.
 *
 * item_t holds it BY VALUE (ls_dir.cpp / GLES2_menu.cpp / GLES2_itemzflow.cpp use
 * `item.extra_data.extra_sfo_data`), while sql.cpp uses `item.extra_data->extra_sfo_data`.
 * operator-> returning `this` makes both spellings valid on the same object,
 * and a by-value member keeps item_t copyable (a unique_ptr member made it
 * move-only and left extra_data == nullptr -> crash).
 */

#include <memory>
#include <unordered_map>
#include <string>
#include <utility>

struct ItemExtraData {
    std::unordered_map<std::string, std::string> extra_sfo_data;

    ItemExtraData*       operator->()       { return this; }
    const ItemExtraData* operator->() const { return this; }

    // Allow boolean check: if (!item.extra_data) - returns true if extra_sfo_data is empty
    explicit operator bool() const { return !extra_sfo_data.empty(); }
    bool empty() const { return extra_sfo_data.empty(); }

    // sql.cpp still does `item.extra_data = std::make_unique<ItemExtraData>();`
    ItemExtraData& operator=(std::unique_ptr<ItemExtraData>&& p) {
        if (p) extra_sfo_data = std::move(p->extra_sfo_data);
        else   extra_sfo_data.clear();
        return *this;
    }
};
