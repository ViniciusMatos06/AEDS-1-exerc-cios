#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <limits> // para numeric_limits

using namespace std;

// Assinaturas das funções
int gerarCodigoUsuario();
void menu();
void cadastrarCliente();
void cadastrarFuncionarios();
void cadastrarEstadia();
void cadastrarQuarto();
void filtrarFuncionariosClientes();

// Definição das classes e atributos correspondentes
class Pessoa{
public:
    int codigo;
    string nome;
    string telefone;
};
class Cliente: public Pessoa{
public:
    string endereco;
};
class Funcionario: public Pessoa{
public:
    float salario;
    string cargo;
};
class Estadia{
public:
    int codigoEstadia;
    int codigoCliente;
    int quantidadeDiarias;
    int numQuarto;
    string dataEntrada;
    string dataSaida;
};
class Quarto{
public:
    int numQuarto;
    int quantidadeHospedes;
    int quantidadeQuartos;
    float valorDiaria;
    string status;
};

// Função main para controle de fluxo
int main(){
    // Inicializar o gerador (Seed)
    srand(static_cast<unsigned int>(time(0)));

    // Loop principal do menu
    bool running = true;
    while (running) {
        cout << "========================================\n";
        cout << "        HOTEL DESCANSO GARANTIDO        \n";
        cout << "========================================\n\n";
        cout << "------------------MENU------------------\n";
        cout << "SELECIONE UMA OPCAO\n";
        cout << "[1] CADASTRAR CLIENTE\n";
        cout << "[2] CADASTRAR FUNCIONARIO\n";
        cout << "[3] CADASTRAR ESTADIA\n";
        cout << "[4] CADASTRAR QUARTO\n";
        cout << "[5] FILTRAR FUNCIONARIOS E CLIENTES\n";
        cout << "[6] FECHAR PROGRAMA\n";
        cout << "========================================\n";
        cout << "OPCAO: ";

        int option;
        if (!(cin >> option)) {
            // entrada inválida — limpar e continuar
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Entrada invalida. Tente novamente.\n\n";
            continue;
        }

        // tratar opções
        switch(option){
            case 1: cadastrarCliente(); break;
            case 2: cadastrarFuncionarios(); break;
            case 3: cadastrarEstadia(); break;
            case 4: cadastrarQuarto(); break;
            case 5: filtrarFuncionariosClientes(); break;
            case 6: running = false; break;
            default:
                cout << "Opcao invalida. Tente novamente.\n";
        }

        cout << "\n"; // separador
    }

    cout << "Programa encerrado.\n";
    return 0;
}

// Funções e procedimentos

//Função para limpar a tela
void limparTela(){
    system("cls");
}

int gerarCodigoUsuario(){
    const int MIN = 10000;
    const int MAX = 99999;
    int numeroAleatorio = (rand() % (MAX - MIN + 1)) + MIN;
    return numeroAleatorio;
}

// Função para cadastro de novos clientes
void cadastrarCliente(){

    ofstream arquivo("dadosClientes.txt", ios::app); // append

    if(!arquivo.is_open()){
        cout << "Erro ao abrir o arquivo para salvar seus dados."<< endl;
        return;
    }

    cout << "\n=== CADASTRO DE CLIENTES ===\n";

    Cliente novoCliente;

    novoCliente.codigo = gerarCodigoUsuario();
    cout << "CODIGO GERADO: " << novoCliente.codigo << "\n";

    // limpar buffer antes do primeiro getline (importante)
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "NOME COMPLETO : ";
    getline(cin, novoCliente.nome);

    cout << "ENDERECO (RUA,BAIRRO,CIDADE) : ";
    getline(cin, novoCliente.endereco);

    cout << "TELEFONE (SOMENTE NUMEROS) : ";
    getline(cin, novoCliente.telefone);

    // Gravando no arquivo (uma linha por cliente, separador ;)
    arquivo << novoCliente.codigo << ";"
            << novoCliente.nome << ";"
            << novoCliente.endereco << ";"
            << novoCliente.telefone << "\n";

    arquivo.close();
    cout << "\nUsuário cadastrado com sucesso!\n";
}

// Função para cadastro de novos funcionários
void cadastrarFuncionarios(){
    cout << "\nCADASTRO DE FUNCIONARIOS (a implementar)\n";
}

// Função para cadastro de nova estadia
void cadastrarEstadia(){
    cout << "\nCADASTRO DE ESTADIA (a implementar)\n";
}

// Função para cadastro de novo quarto
void cadastrarQuarto(){
    cout << "\nCADASTRO DE QUARTO (a implementar)\n";
}

// Função para filtrar funcionários e clientes
void filtrarFuncionariosClientes(){
    cout << "\nFILTRO DE FUNCIONARIOS E CLIENTES (a implementar)\n";
}
