#include <stdio.h>
#include <stdlib.h>

#define ARQUIVO "clientes.dat"
#define TOTAL_REGISTROS 100

typedef struct {
    int conta;
    char nome[50];
    float saldo;
} Cliente;

void cadastrarCliente(FILE *arquivo);
void consultarCliente(FILE *arquivo);
void atualizarSaldo(FILE *arquivo);
void encerrarConta(FILE *arquivo);
void listarClientes(FILE *arquivo);

int main() {
    FILE *arquivo;
    Cliente clienteVazio = {0, "", 0.0};

    arquivo = fopen(ARQUIVO, "rb");

    if (arquivo == NULL) {
        arquivo = fopen(ARQUIVO, "wb");

        for (int i = 0; i < TOTAL_REGISTROS; i++) {
            fwrite(&clienteVazio, sizeof(Cliente), 1, arquivo);
        }

        fclose(arquivo);
    } else {
        fclose(arquivo);
    }

    int opcao;

    do {
        arquivo = fopen(ARQUIVO, "r+b");

        printf("\n===== MENU =====\n");
        printf("1. Cadastrar cliente\n");
        printf("2. Consultar cliente\n");
        printf("3. Atualizar saldo\n");
        printf("4. Encerrar conta\n");
        printf("5. Listar clientes\n");
        printf("6. Repetir listagem usando rewind\n");
        printf("7. Encerrar\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch(opcao) {
            case 1:
                cadastrarCliente(arquivo);
                break;

            case 2:
                consultarCliente(arquivo);
                break;

            case 3:
                atualizarSaldo(arquivo);
                break;

            case 4:
                encerrarConta(arquivo);
                break;

            case 5:
                listarClientes(arquivo);
                break;

            case 6:
                rewind(arquivo);
                printf("\nArquivo reposicionado para o inicio.\n");
                listarClientes(arquivo);
                break;

            case 7:
                printf("Programa encerrado.\n");
                break;

            default:
                printf("Opcao invalida.\n");
        }

        fclose(arquivo);

    } while (opcao != 7);

    return 0;
}

void cadastrarCliente(FILE *arquivo) {
    Cliente cliente;

    printf("Numero da conta (1-100): ");
    scanf("%d", &cliente.conta);

    if (cliente.conta < 1 || cliente.conta > TOTAL_REGISTROS) {
        printf("Conta invalida.\n");
        return;
    }

    fseek(arquivo, (cliente.conta - 1) * sizeof(Cliente), SEEK_SET);

    Cliente temp;
    fread(&temp, sizeof(Cliente), 1, arquivo);

    if (temp.conta != 0) {
        printf("Conta ja cadastrada.\n");
        return;
    }

    printf("Nome: ");
    scanf(" %[^\n]", cliente.nome);

    printf("Saldo: ");
    scanf("%f", &cliente.saldo);

    fseek(arquivo, (cliente.conta - 1) * sizeof(Cliente), SEEK_SET);
    fwrite(&cliente, sizeof(Cliente), 1, arquivo);

    printf("Cliente cadastrado com sucesso.\n");
}

void consultarCliente(FILE *arquivo) {
    int conta;
    Cliente cliente;

    printf("Numero da conta: ");
    scanf("%d", &conta);

    fseek(arquivo, (conta - 1) * sizeof(Cliente), SEEK_SET);

    fread(&cliente, sizeof(Cliente), 1, arquivo);

    if (cliente.conta == 0) {
        printf("Conta nao encontrada.\n");
    } else {
        printf("\nConta: %d\n", cliente.conta);
        printf("Nome : %s\n", cliente.nome);
        printf("Saldo: %.2f\n", cliente.saldo);
    }
}

void atualizarSaldo(FILE *arquivo) {
    int conta;
    float valor;
    Cliente cliente;

    printf("Numero da conta: ");
    scanf("%d", &conta);

    fseek(arquivo, (conta - 1) * sizeof(Cliente), SEEK_SET);

    fread(&cliente, sizeof(Cliente), 1, arquivo);

    if (cliente.conta == 0) {
        printf("Conta nao encontrada.\n");
        return;
    }

    printf("Saldo atual: %.2f\n", cliente.saldo);
    printf("Novo valor a adicionar (negativo para saque): ");
    scanf("%f", &valor);

    cliente.saldo += valor;

    fseek(arquivo, (conta - 1) * sizeof(Cliente), SEEK_SET);
    fwrite(&cliente, sizeof(Cliente), 1, arquivo);

    printf("Saldo atualizado.\n");
}

void encerrarConta(FILE *arquivo) {
    int conta;

    printf("Numero da conta: ");
    scanf("%d", &conta);

    Cliente vazio = {0, "", 0.0};

    fseek(arquivo, (conta - 1) * sizeof(Cliente), SEEK_SET);
    fwrite(&vazio, sizeof(Cliente), 1, arquivo);

    printf("Conta encerrada.\n");
}

void listarClientes(FILE *arquivo) {
    Cliente cliente;

    rewind(arquivo);

    printf("\n===== CLIENTES =====\n");

    while (fread(&cliente, sizeof(Cliente), 1, arquivo) == 1) {
        if (cliente.conta != 0) {
            printf("Conta: %d\n", cliente.conta);
            printf("Nome : %s\n", cliente.nome);
            printf("Saldo: %.2f\n", cliente.saldo);
            printf("---------------------\n");
        }
    }
}