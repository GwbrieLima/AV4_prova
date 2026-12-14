#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <limits>
#include <iomanip>
#include "carrinho.h"
#include "car_comum.h"
#include "car_premium.h"

using namespace std;

int main() {

    vector<unique_ptr<Carrinho>> carrinhos;

    int opcao;

    do {

        cout << "\n========== CARRINHO DE COMPRAS ==========\n";
        cout << "1 - Cadastrar carrinho\n";
        cout << "2 - Adicionar produto\n";
        cout << "3 - Remover produto\n";
        cout << "4 - Consultar total\n";
        cout << "5 - Exibir carrinho\n";
        cout << "6 - Aplicar desconto (Premium)\n";
        cout << "7 - Exibir historico\n";
        cout << "0 - Sair\n";
        cout << "Escolha: ";

        cin >> opcao;

        if (cin.fail()) {

            cin.clear();

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Opcao invalida!\n";

            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (opcao == 1) {

            string codigo, cliente;
            int tipo;

            cout << "\nCodigo do carrinho: ";
            getline(cin, codigo);

            cout << "Nome do cliente: ";
            getline(cin, cliente);

            bool existe = false;

            for (const auto& c : carrinhos) {

                if (c->getCodigo() == codigo) {
                    existe = true;
                    break;
                }
            }

            if (existe || codigo.empty() || cliente.empty()) {

                cout << "Codigo duplicado ou dados invalidos!\n";

                continue;
            }

            cout << "\nTipo de carrinho:\n";
            cout << "1 - Comum\n";
            cout << "2 - Premium\n";
            cout << "Escolha: ";

            cin >> tipo;

            if (cin.fail()) {

                cin.clear();

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Tipo invalido!\n";

                continue;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (tipo == 1) {

                carrinhos.push_back(
                    make_unique<CarrinhoComum>(codigo, cliente)
                );

                cout << "Carrinho comum cadastrado!\n";

            } else if (tipo == 2) {

                carrinhos.push_back(
                    make_unique<CarrinhoPremium>(codigo, cliente)
                );

                cout << "Carrinho premium cadastrado!\n";

            } else {

                cout << "Tipo invalido!\n";
            }
        }

        else if (opcao >= 2 && opcao <= 7) {

            string codigo;

            cout << "\nCodigo do carrinho: ";
            getline(cin, codigo);

            Carrinho* carrinho = nullptr;

            for (auto& c : carrinhos) {

                if (c->getCodigo() == codigo) {

                    carrinho = c.get();

                    break;
                }
            }

            if (carrinho == nullptr) {

                cout << "Carrinho nao encontrado!\n";

                continue;
            }

            if (opcao == 2) {

                string nome;
                double preco;
                int qtd;

                cout << "Nome do produto: ";
                getline(cin, nome);

                cout << "Preco: ";
                cin >> preco;

                cout << "Quantidade: ";
                cin >> qtd;

                if (cin.fail()) {

                    cin.clear();

                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    cout << "Valores invalidos!\n";

                    continue;
                }

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                carrinho->adicionarItem(nome, preco, qtd);
            }

            else if (opcao == 3) {

                string nome;

                cout << "Nome do produto: ";
                getline(cin, nome);

                carrinho->removerItem(nome);
            }

            else if (opcao == 4) {

                cout << fixed << setprecision(2);

                cout << "\nTotal do carrinho: R$ "
                     << carrinho->consultarTotal() << endl;
            }

            else if (opcao == 5) {

                carrinho->exibirCarrinho();
            }

            else if (opcao == 6) {

                CarrinhoPremium* premium =
                    dynamic_cast<CarrinhoPremium*>(carrinho);

                if (premium != nullptr) {

                    premium->aplicarDesconto();

                } else {

                    cout << "Desconto permitido apenas no Premium!\n";
                }
            }

            else if (opcao == 7) {

                carrinho->exibirHistorico();
            }
        }

        else if (opcao != 0) {

            cout << "Opcao invalida!\n";
        }

    } while (opcao != 0);

    cout << "\nSistema encerrado!\n";

    return 0;
}