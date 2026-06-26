#include "AeroportSystem.h"

// AeroPort runs as an interactive console application. Commands are read from
// standard input, one per line, exactly as shown in the assignment's sample
// interface (login, register, build-runway, book-ticket, etc.). Run the
// compiled program and type commands, or pipe a text file of commands into it,
// e.g.: ./AeroPort < commands.txt
int main() {
    AeroportSystem::instance().run();
    return 0;
}
