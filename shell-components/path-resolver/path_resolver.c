#define _POSIX_C_SOURCE 200809L

#include <unistd.h>
#include <stdlib.h>

#include "../include/shell.h"

static int get_executable_path(char* buf, size_t capacity){
    if(capacity == 0)
        return -1;

    ssize_t bytes_read = readlink("/proc/self/exe", buf, capacity);

    if(bytes_read == -1)
        return -1;

    if((size_t) bytes_read == capacity)
        return -1;

    buf[bytes_read] = '\0';
    return 0;
}

static int split_last(char* buf){
    if(!buf)
        return -1;

    size_t size = 0;
    while(buf[size] != '\0')
        size++;

    for(size_t i = size ; i > 0 ; i--){
        if(buf[i-1] == '/'){
            buf[i] = '\0';
            return 0;
        }
    }

    return -1;
}

static int prepend_path(const char *dir, const char *old_path, char *out, size_t capacity){
    if(!dir || !old_path ||!out)
        return -1;

    size_t dirSize = 0;
    while(dir[dirSize] != '\0')
        dirSize++;

    size_t oldSize = 0;
    while(old_path[oldSize] != '\0')
        oldSize++;

    if(oldSize == 0 && dirSize + oldSize + 1 > capacity)
        return -1;

    else if(oldSize != 0 && dirSize + oldSize + 2 > capacity)
        return -1;


    size_t ref = 0;
    size_t it = 0;

    while(dir[ref]!='\0'){
        out[it] = dir[ref];
        it++;
        ref++;
    }

    ref = 0;

    if(old_path[ref]=='\0'){
        out[it] = '\0';
        return 0;
    }

    out[it] = ':';
    it++;

    while(old_path[ref] != '\0'){
        out[it] = old_path[ref];
        it++;
        ref++;
    }

    out[it] = '\0';
    return 0;
}

int init_path(void){
    char buf[256];

    if(get_executable_path(buf, sizeof(buf)) == -1)
        return -1;

    if(split_last(buf) == -1)
        return -1;

    const char* env_path = getenv("PATH");
    if(!env_path)
        env_path = "/usr/bin:/bin";

    char out [512];

    if(prepend_path(buf, env_path , out , sizeof(out)) == -1)
        return -1;

    return setenv("PATH", out, 1);
}

