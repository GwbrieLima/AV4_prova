#include "carrinho.h"
#include <iostream>
#include <iomanip>

using namespace std;

Carrinho::Carrinho(string codigo, string cliente) {
    this->codigo = codigo;
    this->cliente = cliente;
    this->total = 0.0;
}

void Carrinho::registrarHistorico(string operacao) {
    historico.push_back(operacao);
}

string Carrinho::getCodigo() const {
    return codigo;
}

bool Carrinho::removerItem(string nome) {

    for (int i = 0; i < (int)itens.size(); i++) {

        if (itens[i].nome == nome) {

            total -= itens[i].preco * itens[i].quantidade;

            registrarHistorico("Produto removido: " + nome);

            itens.erase(itens.begin() + i);

            cout << "Produto removido com sucesso!\n";

            return true;
        }
    }

    registrarHistorico("Tentativa de remover produto inexistente: " + nome);

    cout << "Produto nao encontrado!\n";

    return false;
}

double Carrinho::consultarTotal() {

    registrarHistorico("Consulta do total");

    return total;
}

void Carrinho::exibirCarrinho() {

    registrarHistorico("Exibicao do carrinho");

    cout << "\n========== CARRINHO ==========\n";

    cout << "Codigo: " << codigo << endl;
    cout << "Cliente: " << cliente << endl;

    if (itens.empty()) {
        cout << "Carrinho vazio!\n";
    }

    for (const Item& item : itens) {

        cout << "\nProduto: " << item.nome << endl;

        cout << "Preco: R$ "
             << fixed << setprecision(2)
             << item.preco << endl;

        cout << "Quantidade: "
             << item.quantidade << endl;

        cout << "Subtotal: R$ "
             << item.preco * item.quantidade << endl;
    }

    cout << "\nTOTAL: R$ "
         << fixed << setprecision(2)
         << total << endl;

    cout << "==============================\n";
}

void Carrinho::exibirHistorico() {

    registrarHistorico("Consulta do historico");

    cout << "\n========== HISTORICO ==========\n";

    if (historico.empty()) {
        cout << "Nenhuma transacao registrada.\n";
    }

    for (const string& operacao : historico) {
        cout << "- " << operacao << endl;
    }

    cout << "===============================\n";
}