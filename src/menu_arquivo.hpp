#pragma once

#include "labirinto.hpp"

#include <optional>

void carregar(std::optional<Labirinto>& lab);
void salvar(std::optional<Labirinto>& lab);
void desenharNaTela(std::optional<Labirinto>& lab);
