#include "car_premium.h"
#include <iostream>
#include <iomanip>

using namespace std;

CarrinhoPremium::CarrinhoPremium(string codigo, string cliente)
    : Carrinho(codigo, cliente) {

    taxaDesconto = 10.0;
    descontoAplicado = false;
}

void CarrinhoPremium::restaurarTotal() {

    if (descontoAplicado) {

        total = total / (1.0 - taxaDesconto / 100.0);

        descontoAplicado = false;

        registrarHistorico("Desconto anterior desfeito para atualizar carrinho");
    }
}

bool CarrinhoPremium::adicionarItem(string nome, double preco, int qtd) {

    if (nome.empty() || preco <= 0 || qtd <= 0) {

        registrarHistorico("Adicao recusada: dados invalidos");

        cout << "Dados invalidos!\n";

        return false;
    }

    for (const Item& item : itens) {

        if (item.nome == nome && item.preco != preco) {

            registrarHistorico("Adicao recusada: preco diferente");

            cout << "Produto ja cadastrado com outro preco!\n";

            return false;
        }
    }

    restaurarTotal();

    for (Item& item : itens) {

        if (item.nome == nome) {

            item.quantidade += qtd;

            total += preco * qtd;

            registrarHistorico("Quantidade aumentada: " + nome);

            cout << "Produto atualizado!\n";

            return true;
        }
    }

    Item novoItem;

    novoItem.nome = nome;
    novoItem.preco = preco;
    novoItem.quantidade = qtd;

    itens.push_back(novoItem);

    total += preco * qtd;

    registrarHistorico("Produto adicionado: " + nome);

    cout << "Produto adicionado com sucesso!\n";

    return true;
}

bool CarrinhoPremium::removerItem(string nome) {

    restaurarTotal();

    return Carrinho::removerItem(nome);
}

void CarrinhoPremium::aplicarDesconto() {

    if (itens.empty()) {

        registrarHistorico("Desconto recusado: carrinho vazio");

        cout << "Nao e possivel aplicar desconto em carrinho vazio!\n";

        return;
    }

    if (descontoAplicado) {

        registrarHistorico("Desconto recusado: ja aplicado");

        cout << "O desconto ja foi aplicado!\n";

        return;
    }

    double desconto = total * (taxaDesconto / 100.0);

    total -= desconto;

    descontoAplicado = true;

    registrarHistorico("Desconto de 10% aplicado");

    cout << "\nDesconto aplicado com sucesso!\n";

    cout << "Valor descontado: R$ "
         << fixed << setprecision(2) << desconto << endl;

    cout << "Novo total: R$ " << total << endl;
}

void CarrinhoPremium::exibirCarrinho() {

    cout << "\nTipo: Carrinho Premium\n";

    Carrinho::exibirCarrinho();

    cout << "Desconto disponivel: "
         << taxaDesconto << "%\n";

    if (descontoAplicado) {
        cout << "Desconto ja aplicado.\n";
    }
}