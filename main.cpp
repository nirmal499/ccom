#include <cstdio>
#include <ccom.hpp>

int main()
{
    ccom::compiler_error_code res = ccom::compile_file("./test.c","./test", 0);
    std::printf("Response: %s\n", ccom::error_code_to_string(res));
    return 0;
}