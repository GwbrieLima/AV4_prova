#include "car_comum.h"
#include <iostream>

using namespace std;

CarrinhoComum::CarrinhoComum(string codigo, string cliente)
    : Carrinho(codigo, cliente) {

    limiteItens = 10;
}

bool CarrinhoComum::adicionarItem(string nome, double preco, int qtd) {

    if (nome.empty() || preco <= 0 || qtd <= 0) {

        registrarHistorico("Adicao recusada: dados invalidos");

        cout << "Dados invalidos!\n";

        return false;
    }

    int quantidadeAtual = 0;

    for (const Item& item : itens) {
        quantidadeAtual += item.quantidade;
    }

    if (quantidadeAtual + qtd > limiteItens) {

        registrarHistorico("Adicao recusada: limite de itens");

        cout << "Limite de 10 unidades atingido!\n";

        return false;
    }

    for (Item& item : itens) {

        if (item.nome == nome) {

            if (item.preco != preco) {

                registrarHistorico(
                    "Adicao recusada: preco diferente para " + nome
                );

                cout << "Produto ja cadastrado com outro preco!\n";

                return false;
            }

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

void CarrinhoComum::exibirCarrinho() {

    cout << "\nTipo: Carrinho Comum\n";

    Carrinho::exibirCarrinho();

    int quantidade = 0;

    for (const Item& item : itens) {
        quantidade += item.quantidade;
    }

    cout << "Unidades: " << quantidade
         << "/" << limiteItens << endl;
}