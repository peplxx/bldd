

#include "bldd/scanner.h"
int main()
{
    bldd::Scanner scanner({ "/workspace",
        "/usr/bin" });
    scanner.scan();
    return 0;
}
