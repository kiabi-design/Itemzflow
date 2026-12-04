/*
 * Minimal libtag/fileref.h stub for OpenOrbis toolchain
 * Provides TagLib FileRef functionality for audio metadata
 */

#ifndef LIBTAG_FILEREF_H
#define LIBTAG_FILEREF_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

// Opaque types
typedef struct TagLib_FileRef TagLib_FileRef;
typedef struct TagLib_Tag TagLib_Tag;
typedef struct TagLib_AudioProperties TagLib_AudioProperties;

// String type (simplified)
typedef struct {
    const char* data;
    size_t size;
} TagLib_String;

// FileRef functions
TagLib_FileRef* TagLib_FileRef_new(const char* fileName, int readAudioProperties = 1, int audioPropertiesStyle = 0);
void TagLib_FileRef_delete(TagLib_FileRef* file);
int TagLib_FileRef_isNull(const TagLib_FileRef* file);

// Tag access
TagLib_Tag* TagLib_FileRef_tag(const TagLib_FileRef* file);

// Audio properties access
TagLib_AudioProperties* TagLib_FileRef_audioProperties(const TagLib_FileRef* file);

// Tag functions
const TagLib_String* TagLib_Tag_title(const TagLib_Tag* tag);
const TagLib_String* TagLib_Tag_artist(const TagLib_Tag* tag);
const TagLib_String* TagLib_Tag_album(const TagLib_Tag* tag);
const TagLib_String* TagLib_Tag_comment(const TagLib_Tag* tag);
const TagLib_String* TagLib_Tag_genre(const TagLib_Tag* tag);
int TagLib_Tag_year(const TagLib_Tag* tag);
int TagLib_Tag_track(const TagLib_Tag* tag);

// Audio properties functions
int TagLib_AudioProperties_length(const TagLib_AudioProperties* props);
int TagLib_AudioProperties_bitrate(const TagLib_AudioProperties* props);
int TagLib_AudioProperties_sampleRate(const TagLib_AudioProperties* props);
int TagLib_AudioProperties_channels(const TagLib_AudioProperties* props);

// String functions
const char* TagLib_String_toCString(const TagLib_String* str, int encoding = 0);
void TagLib_String_delete(TagLib_String* str);

#ifdef __cplusplus
}
#endif

#endif // LIBTAG_FILEREF_H