/*
 * Minimal dumper.h stub for OpenOrbis toolchain
 * Provides declarations for PS4 game dumping functionality
 * Original from PS4 SDK / Itemzflow project
 */

#ifndef DUMPER_H
#define DUMPER_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Dumper types and constants
typedef enum {
    DUMPER_TYPE_GAME = 0,
    DUMPER_TYPE_PATCH = 1,
    DUMPER_TYPE_DLC = 2,
    DUMPER_TYPE_FPKG = 3
} dumper_type_t;

typedef struct {
    char title_id[16];
    char title_name[256];
    uint64_t size;
    dumper_type_t type;
    int is_fpkg;
} dumper_entry_t;

typedef struct {
    dumper_entry_t* entries;
    size_t count;
    size_t capacity;
} dumper_list_t;

// Function declarations (stubs)
int dumper_init(void);
void dumper_fini(void);
int dumper_list_games(dumper_list_t* list);
int dumper_dump_game(const char* title_id, const char* output_path, int flags);
int dumper_dump_patch(const char* title_id, const char* output_path);
int dumper_dump_dlc(const char* title_id, const char* output_path);
int dumper_create_fpkg(const char* title_id, const char* output_path);
void dumper_free_list(dumper_list_t* list);

// Progress callback type
typedef void (*dumper_progress_cb_t)(float progress, const char* status, void* user_data);
void dumper_set_progress_callback(dumper_progress_cb_t cb, void* user_data);

#ifdef __cplusplus
}
#endif

#endif // DUMPER_H