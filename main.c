#include <stdio.h>

// This wrapper function isn't necessary, it's just for convenience.
static
void* get_embedded_data(size_t* size_out)
{
    // The linker command `ld -r -b binary -o <output_path>.o <file_path> produces these symbols:
    // extern char _binary_<file_path>_start[];
    // extern char _binary_<file_path>_end[];
    // extern char _binary_<file_path>_size[]; // Do not use this! It's not always what you expect.

    // Be careful with the input path in the linker command! All characters affect the linker symbol.
    // E.g., `ld -r -b binary -o out.o file.txt` produces `_binary_file_txt_start`,
    // but `ld -r -b binary -o out.o ./file.txt` produces `_binary___file_txt_start` (the "./" became "__").
    // You can find the exact symbol names by running `objdump --syms out.o` on the output file.

    // If you use `ld -r -b binary -o out.o file.txt`, these are the resulting symbols in out.o:
    extern char _binary_file_txt_start[];
    extern char _binary_file_txt_end[];

    *size_out = _binary_file_txt_end - _binary_file_txt_start;
    return _binary_file_txt_start;
}

int main(void)
{
    size_t data_size;
    void* data = get_embedded_data(&data_size);
    printf("%*s\n", (int)data_size, (char*)data);
}
