#ifndef CARRINHO_H
#define CARRINHO_H

#include "op_carrinhos.cpp"
#include <vector>
#include <string>

using namespace std;

struct Item {
    string nome;
    double preco;
    int quantidade;
};

class Carrinho : public IOperacoesCarrinho {
protected:
    string codigo;
    string cliente;
    double total;
    vector<Item> itens;
    vector<string> historico;

    void registrarHistorico(string operacao);

public:
    Carrinho(string codigo, string cliente);

    virtual bool adicionarItem(string nome, double preco, int qtd) = 0;

    bool removerItem(string nome) override;
    double consultarTotal() override;
    void exibirCarrinho() override;

    string getCodigo() const;
    void exibirHistorico();

    virtual ~Carrinho() {}
};

#endif