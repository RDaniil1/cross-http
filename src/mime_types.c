#include "mime_types.h"

#include <string.h>
#include <strings.h> 

typedef struct {
    const char *extension;
    const char *content_type;
} mime_type_t;

static const mime_type_t mime_types[] = {
    {"audio", "audio/mpeg"},
    {"json", "application/json"},
    {"jpg", "image/jpeg"},
    {NULL, NULL}
};

const char* get_content_type(const char *filename) {
    const char *dot = strrchr(filename, '.');
    if (!dot) {
        return "application/octet-stream";  
    } 
    dot++;
    for (const mime_type_t *mt = mime_types; mt->extension; mt++) {
        if (strcasecmp(mt->extension, dot) == 0) {
            return mt->content_type;
        }
    }
    return "application/octet-stream";
}
