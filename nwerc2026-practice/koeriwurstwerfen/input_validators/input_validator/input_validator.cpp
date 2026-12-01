#include "validation.h"

// Read one integer.

int main(int argc, char *argv[]) {
    InputValidator v(argc, argv);
    v.read_integer("n", 2, 1e15);
    v.newline();
}
