#ifndef CAR_COMUM_H
#define CAR_COMUM_H

#include "carrinho.h"

class CarrinhoComum : public Carrinho {
private:
    int limiteItens;

public:
    CarrinhoComum(string codigo, string cliente);

    bool adicionarItem(string nome, double preco, int qtd) override;

    void exibirCarrinho() override;
};

#endif