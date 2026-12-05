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
TagLib_FileRef* TagLib_FileRef_new(const char* fileName, int readAudioProperties, int audioPropertiesStyle);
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
const char* TagLib_String_toCString(const TagLib_String* str, int encoding);
void TagLib_String_delete(TagLib_String* str);

#ifdef __cplusplus
}
#endif

// C++ wrapper namespace for TagLib (to match TagLib::FileRef usage)
#ifdef __cplusplus
namespace TagLib {

class String {
public:
    String() : c_str_(nullptr) {}
    String(const char* str) : c_str_(str) {}
    const char* toCString(bool) const { return c_str_; }
    bool isEmpty() const { return c_str_ == nullptr || c_str_[0] == '\0'; }
private:
    const char* c_str_;
};

class Tag {
public:
    Tag() : tag_(nullptr) {}
    explicit Tag(TagLib_Tag* t) : tag_(t) {}
    String title() const { return String(TagLib_Tag_title(tag_)->data); }
    String artist() const { return String(TagLib_Tag_artist(tag_)->data); }
    String album() const { return String(TagLib_Tag_album(tag_)->data); }
    String comment() const { return String(TagLib_Tag_comment(tag_)->data); }
    String genre() const { return String(TagLib_Tag_genre(tag_)->data); }
    int year() const { return TagLib_Tag_year(tag_); }
    int track() const { return TagLib_Tag_track(tag_); }
private:
    TagLib_Tag* tag_;
};

class AudioProperties {
public:
    AudioProperties() : props_(nullptr) {}
    explicit AudioProperties(TagLib_AudioProperties* p) : props_(p) {}
    int length() const { return TagLib_AudioProperties_length(props_); }
    int bitrate() const { return TagLib_AudioProperties_bitrate(props_); }
    int sampleRate() const { return TagLib_AudioProperties_sampleRate(props_); }
    int channels() const { return TagLib_AudioProperties_channels(props_); }
private:
    TagLib_AudioProperties* props_;
};

class FileRef {
public:
    FileRef() : file_(nullptr), tag_(nullptr), audio_props_(nullptr) {}
    explicit FileRef(const char* fileName, int readAudioProperties = 1, int audioPropertiesStyle = 0) {
        file_ = TagLib_FileRef_new(fileName, readAudioProperties, audioPropertiesStyle);
    }
    ~FileRef() {
        if (file_) TagLib_FileRef_delete(file_);
        if (tag_) delete tag_;
        if (audio_props_) delete audio_props_;
    }

    bool isNull() const { return file_ == nullptr || TagLib_FileRef_isNull(file_); }

    Tag* tag() {
        if (!tag_ && file_) {
            TagLib_Tag* t = TagLib_FileRef_tag(file_);
            if (t) tag_ = new Tag(t);
        }
        return tag_;
    }

    AudioProperties* audioProperties() {
        if (!audio_props_ && file_) {
            TagLib_AudioProperties* p = TagLib_FileRef_audioProperties(file_);
            if (p) audio_props_ = new AudioProperties(p);
        }
        return audio_props_;
    }

private:
    TagLib_FileRef* file_;
    Tag* tag_;
    AudioProperties* audio_props_;
};

} // namespace TagLib
#endif

#endif // LIBTAG_FILEREF_H