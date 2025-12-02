#include <assert.h>
#include <stdlib.h>
#include <stdio.h>

#include "reading.h"
#include "lib/tree/diff_dump.h"

int main()
{
    Tree_t *tree = GetGraph();
    TreeDump(tree, __FILE__, __FUNCTION__, __LINE__, "Dump in main", 0);

    return 0;
}
