// Port: Cordial bionic linker -> libnx. libroblox.so is Android/bionic;
// on Switch it must be dlopen'd through a bionic shim (cordial-load).
// This stub proves the payload is present and reports the real load gate.
#include <cstdio>
#include <sys/stat.h>

namespace cordial_switch {

bool libroblox_present(const char* path, long long* size_out) {
    struct stat st;
    if (stat(path, &st) != 0) return false;
    if (size_out) *size_out = (long long)st.st_size;
    return true;
}

} // namespace cordial_switch
