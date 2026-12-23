/* The module data loader on a made-up module. */
#include "module_data.h"

#include "check.h"

#include <string.h>

static unsigned char data[12], bss[8];
static const ModuleSection sections[] = {{4, sizeof(data), data}, {0, sizeof(bss), bss}};
static const ModuleReloc relocs[] = {
    {0, 1, 0, 4},               /* data[0] points to bss + 4 */
    {0, MODULE_FUNCTION, 4, 0}, /* data[4] points to a function */
};
static const char *const functions[] = {"callee"};

static int callee;

static const void *resolve(void *context, const char *name)
{
    return context && !strcmp(name, "callee") ? &callee : NULL;
}

static uint32_t word_at(const unsigned char *p)
{
    uint32_t w;
    memcpy(&w, p, 4);
    return w;
}

int main(void)
{
    static const unsigned char file[16] = {'h', 'e', 'a', 'd', 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3};
    uint32_t hash = 0x811C9DC5u;
    const char *missing = NULL;
    ModuleData module = {"TEST.XFF", sizeof(file), 0, sections, 2, relocs, 2, functions, 1};

    for (size_t i = 0; i < sizeof(file); i++)
        hash = (hash ^ file[i]) * 0x01000193u;
    module.file_hash = hash;

    CHECK_EQ(module_data_load(&module, file, sizeof(file) - 1, resolve, &callee, NULL), MODULE_ERR_FILE);
    CHECK_EQ(module_data_load(&module, file, sizeof(file), resolve, NULL, &missing), MODULE_ERR_SYMBOL);
    CHECK(missing && !strcmp(missing, "callee"));

    bss[0] = 9;
    CHECK_EQ(module_data_load(&module, file, sizeof(file), resolve, &callee, NULL), MODULE_OK);
    CHECK_EQ(word_at(data), (uint32_t)(uintptr_t)(bss + 4));
    CHECK_EQ(word_at(data + 4), (uint32_t)(uintptr_t)&callee);
    CHECK_EQ(data[8], 3);
    CHECK_EQ(bss[0], 0);
    return check_finish("test_module_data");
}
