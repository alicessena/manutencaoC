# Sistema de Manutenção de Contas em C

## Sobre o Projeto

Este projeto foi desenvolvido como atividade da disciplina **PIF** com o objetivo de aplicar conceitos de manipulação de arquivos binários utilizando a linguagem C.

O sistema simula um cadastro simples de clientes bancários, permitindo realizar operações de cadastro, consulta, atualização de saldo, remoção de contas e listagem de registros armazenados em arquivo.

Durante o desenvolvimento foram utilizados os conceitos de:

* Estruturas (`struct`)
* Arquivos binários
* Registros de tamanho fixo
* Acesso direto a registros com `fseek()`
* Leitura de dados com `fread()`
* Escrita de dados com `fwrite()`
* Reposicionamento do ponteiro do arquivo com `rewind()`
* Menus interativos
* Modularização através de funções

---

## Objetivo

Criar um sistema de manutenção de contas capaz de armazenar e manipular informações de clientes em um arquivo binário, utilizando acesso direto aos registros para garantir eficiência na consulta e atualização dos dados.

---

## Funcionalidades

### 1. Cadastrar Cliente

Permite cadastrar um novo cliente informando:

* Número da conta
* Nome
* Saldo inicial

O sistema verifica se a conta já está ocupada antes de realizar o cadastro.

### 2. Consultar Cliente

Permite localizar um cliente através do número da conta.

São exibidas as seguintes informações:

* Número da conta
* Nome do cliente
* Saldo atual

### 3. Atualizar Saldo

Permite alterar o saldo de uma conta já existente.

O usuário informa:

* Número da conta
* Valor a ser adicionado ou removido

Valores positivos funcionam como depósito.

Valores negativos funcionam como saque.

### 4. Encerrar Conta

Remove uma conta do sistema.

Em vez de excluir fisicamente o registro do arquivo, o programa substitui os dados por um registro vazio, liberando a posição para futuros cadastros.

### 5. Listar Clientes

Exibe todos os clientes cadastrados no sistema.

A listagem ignora registros vazios.

### 6. Restaurar Leitura com `rewind()`

Reposiciona o ponteiro do arquivo para o início utilizando a função:

```c
rewind(arquivo);
```

Após isso, a leitura dos registros pode ser realizada novamente desde o primeiro cliente.

### 7. Encerrar Programa

Finaliza a execução do sistema.

---

## Estrutura de Dados

Os clientes são armazenados utilizando uma estrutura do tipo:

```c
typedef struct {
    int conta;
    char nome[50];
    float saldo;
} Cliente;
```

### Campos

| Campo | Descrição       |
| ----- | --------------- |
| conta | Número da conta |
| nome  | Nome do cliente |
| saldo | Saldo da conta  |

Todos os registros possuem tamanho fixo, permitindo acesso direto a qualquer posição do arquivo.

---

## Armazenamento em Arquivo

Os dados são armazenados no arquivo:

```text
clientes.dat
```

O arquivo é binário e contém 100 posições fixas.

Cada posição corresponde a uma conta específica.

| Conta | Posição    |
| ----- | ---------- |
| 1     | Registro 0 |
| 2     | Registro 1 |
| 3     | Registro 2 |

Isso permite acessar qualquer registro diretamente sem percorrer todo o arquivo.

---

## Uso do `fseek()`

A função `fseek()` é utilizada para posicionar o ponteiro exatamente na conta desejada.

```c
fseek(
    arquivo,
    (conta - 1) * sizeof(Cliente),
    SEEK_SET
);
```

### Funcionamento

* Conta 1 → posição 0
* Conta 2 → posição `sizeof(Cliente)`
* Conta 3 → posição `2 * sizeof(Cliente)`

Essa abordagem torna as consultas muito mais rápidas.

---

## Uso do `fread()`

A função `fread()` é utilizada para ler registros do arquivo binário.

```c
fread(&cliente, sizeof(Cliente), 1, arquivo);
```

---

## Uso do `fwrite()`

A função `fwrite()` é utilizada para gravar registros no arquivo.

```c
fwrite(&cliente, sizeof(Cliente), 1, arquivo);
```

---

## Uso do `rewind()`

A função `rewind()` reposiciona o ponteiro do arquivo para o início.

```c
rewind(arquivo);
```

Essa funcionalidade foi utilizada para permitir uma nova leitura completa dos registros.

---

## Desenvolvimento

O desenvolvimento foi realizado seguindo os requisitos propostos na atividade.

Primeiramente foi criada a estrutura `Cliente`, responsável por armazenar os dados de cada usuário.

Em seguida foi implementado o sistema de armazenamento em arquivo binário com registros de tamanho fixo. Essa escolha permite utilizar acesso direto aos registros através da função `fseek()`, sem necessidade de percorrer todo o arquivo.

Posteriormente foram desenvolvidas as funcionalidades de cadastro, consulta, atualização, remoção e listagem dos clientes.

Por fim, foi implementada a opção de reposicionar a leitura utilizando `rewind()`, atendendo integralmente aos requisitos da atividade.

---

## Conceitos Aplicados

Durante o projeto foram aplicados os seguintes conceitos da linguagem C:

* Estruturas (`struct`)
* Arquivos binários
* Ponteiros para arquivos (`FILE`)
* Leitura e escrita em arquivos
* Manipulação de posições com `fseek()`
* Leitura com `fread()`
* Escrita com `fwrite()`
* Reposicionamento com `rewind()`
* Modularização com funções
* Estruturas de repetição
* Estruturas de decisão

---


## Conclusão

Este projeto permitiu consolidar conhecimentos sobre manipulação de arquivos binários em C, demonstrando como registros de tamanho fixo podem ser utilizados para criar sistemas de acesso rápido e eficiente.

Todos os requisitos da atividade foram atendidos através da implementação das operações de cadastro, consulta, atualização de saldo, encerramento de conta, listagem de clientes e reposicionamento do ponteiro do arquivo utilizando `rewind()`.
