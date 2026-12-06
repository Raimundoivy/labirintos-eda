#include "semente.hpp"

#include "terminal.hpp"

#include <limits>

namespace {

constexpr unsigned MAIOR_SEMENTE = std::numeric_limits<unsigned>::max();

}

bool lerSemente(unsigned& semente) {
    long long lida = 0;
    if (!ler("semente: ", lida)) {
        return false;
    }
    if (lida < 0 || lida > MAIOR_SEMENTE) {
        std::cout << "a semente vai de 0 a " << MAIOR_SEMENTE << '\n';
        return false;
    }
    semente = lida;
    return true;
}
