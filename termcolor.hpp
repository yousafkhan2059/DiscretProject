
#pragma once
#include <iostream>

namespace termcolor {
    inline std::ostream& reset(std::ostream& stream) { return stream << "\033[0m"; }
    inline std::ostream& red(std::ostream& stream) { return stream << "\033[31m"; }
    inline std::ostream& green(std::ostream& stream) { return stream << "\033[32m"; }
    inline std::ostream& yellow(std::ostream& stream) { return stream << "\033[33m"; }
    inline std::ostream& blue(std::ostream& stream) { return stream << "\033[34m"; }
    inline std::ostream& magenta(std::ostream& stream) { return stream << "\033[35m"; }
    inline std::ostream& cyan(std::ostream& stream) { return stream << "\033[36m"; }
    inline std::ostream& white(std::ostream& stream) { return stream << "\033[37m"; }
    inline std::ostream& orange(std::ostream& stream) { return stream << "\033[37m"; }
}
