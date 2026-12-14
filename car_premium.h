#ifndef CAR_PREMIUM_H
#define CAR_PREMIUM_H

#include "carrinho.h"
#include "desconto.h"

class CarrinhoPremium : public Carrinho, public IDesconto {
private:
    double taxaDesconto;
    bool descontoAplicado;

    void restaurarTotal();

public:
    CarrinhoPremium(string codigo, string cliente);

    bool adicionarItem(string nome, double preco, int qtd) override;
    bool removerItem(string nome) override;

    void aplicarDesconto() override;

    void exibirCarrinho() override;
};

#endif