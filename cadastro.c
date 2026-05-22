#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>


// =============================================================
// 1. DEFINIÇÃO DE ESTRUTURAS E ENUMS
// =============================================================

typedef enum {
    ATIVO,
    INATIVO,
    INADIMPLENTE
} Situacao;

typedef struct {
    char logradouro[100];
    int numero;
    char cep[10];
} Endereco;

typedef struct cliente {
    int id;
    Situacao situacao;
    char nome[100];            
    int idade;
    Endereco endereco;
    float renda;
    struct cliente *prox;
} Cliente;

// =============================================================
// 2. FUNÇÕE DE LIMPAR TELA
// =============================================================

void limparTela() {
    #ifdef _WIN32
        system("cls"); // Limpr para Windows
    #else
        system("clear"); // Limpar para Linux/Mac
    #endif
}

// =============================================================
// 3. FUNÇÕES AUXILIARES DE LISTA
// =============================================================

Cliente* adicionarCliente(Cliente *head, Cliente novoCliente) {
    Cliente *novo = (Cliente*)malloc(sizeof(Cliente));
    if (novo == NULL) {
        printf("Erro ao alocar memoria.\n");
        return head;
    }
    *novo = novoCliente;
    novo->prox = head; // Insere no inicio
    return novo;
}

Cliente* buscarCliente(Cliente *head, int id) {
    Cliente *atual = head;
    while (atual != NULL) {
        if (atual->id == id) return atual;
        atual = atual->prox;
    }
    return NULL;
}

Cliente* removerCliente(Cliente *head, int id) {
    Cliente *atual = head;
    Cliente *anterior = NULL;

    // Caso 1: A cabeça é o nó a ser removido
    if (atual != NULL && atual->id == id) {
        head = atual->prox; // Muda a cabeça
        free(atual);        // Libera a memoria
        return head;
    }

    // Caso 2: Buscar o nó a ser removido
    while (atual != NULL && atual->id != id) {
        anterior = atual;
        atual = atual->prox;
    }

    // Se o nó nao foi encontrado
    if (atual == NULL) return head;

    // Se o nó foi encontrado, ele é removido da lista
    anterior->prox = atual->prox;
    free(atual);
    return head; 
}


void liberarLista(Cliente *head) {
    Cliente *atual = head;
    Cliente *proximo;
    while (atual != NULL) {
        proximo = atual->prox;
        free(atual);             
        atual = proximo;
    }
}

int gerarNovoId(Cliente *head) {
    int maxId = 0;
    Cliente *atual = head;
    while (atual != NULL) {
        if (atual->id > maxId) {
            maxId = atual->id;
        }
        atual = atual->prox;
    }
    return maxId + 1;
}

// =============================================================
// 3. SALVAR ARQUIVOS
// =============================================================

void salvarDados(Cliente *head) {
    FILE *arquivo = fopen("clientes.dat", "wb");
    if (arquivo == NULL) {
        printf("Erro ao abrir arquivo para salvar.\n");
        return;
    }
    Cliente *atual = head;
    while (atual != NULL) {
        fwrite(atual, sizeof(Cliente), 1, arquivo);
        atual = atual->prox;
    }
    fclose(arquivo);
}

Cliente* carregarDados() {
    FILE *arquivo = fopen("clientes.dat", "rb");
    if (arquivo == NULL) return NULL; // Arquivo não existe ainda

    Cliente *head = NULL;
    Cliente temp;
    
    while (fread(&temp, sizeof(Cliente), 1, arquivo)) {
        temp.prox = NULL; 
        head = adicionarCliente(head, temp);
    }
    fclose(arquivo);
    return head;
}

// =============================================================
// 5. INTERFACE
// =============================================================

void imprimirCliente(Cliente *cliente) {
    if (cliente == NULL) {
        printf("\nCliente nao encontrado.\n");
        return;
    }
    printf("\n+--------------------------------------------------+\n");
    printf("| ID: %d\n", cliente->id);
    printf("| Nome: %s\n", cliente->nome);
    printf("| Idade: %d\n", cliente->idade);
    printf("| Renda: R$ %.2f\n", cliente->renda);
    
    char *situacao_str;
    switch (cliente->situacao) {
        case ATIVO: situacao_str = "ATIVO"; break;
        case INATIVO: situacao_str = "INATIVO"; break;
        case INADIMPLENTE: situacao_str = "INADIMPLENTE"; break;
        default: situacao_str = "DESCONHECIDO"; break;
    }
    printf("| Situacao: %s\n", situacao_str);
    
    printf("| Endereco:\n");
    printf("|   Logradouro: %s\n", cliente->endereco.logradouro);
    printf("|   Numero: %d\n", cliente->endereco.numero);
    printf("|   CEP: %s\n", cliente->endereco.cep);
    printf("+--------------------------------------------------+\n");
    
    

}

void cadastrarCliente(Cliente **head) {
    Cliente novo;
    int situacao_opcao;
    
    printf("\n--- CADASTRO DE NOVO CLIENTE ---\n");
    
    novo.id = gerarNovoId(*head);

    printf("Nome: ");
    scanf(" %99[^\n]", novo.nome); 

    printf("Idade: ");
    while (scanf("%d", &novo.idade) != 1 || novo.idade <= 0) {
        printf("Idade invalida. Digite novamente: ");
        while(getchar() != '\n'); 
    }
    
    printf("Renda: R$ ");
    while (scanf("%f", &novo.renda) != 1 || novo.renda < 0) {
        printf("Renda invalida. Digite novamente: R$ ");
        while(getchar() != '\n');
    }

    printf("Situacao (0=ATIVO, 1=INATIVO, 2=INADIMPLENTE): ");
    while (scanf("%d", &situacao_opcao) != 1 || situacao_opcao < 0 || situacao_opcao > 2) {
        printf("Opcao invalida. Digite (0, 1 ou 2): ");
        while(getchar() != '\n');
    }
    novo.situacao = (Situacao)situacao_opcao;

    printf("\n-- Endereco --\n");
    printf("Logradouro: ");
    scanf(" %99[^\n]", novo.endereco.logradouro);
    
    printf("Numero: ");
    while (scanf("%d", &novo.endereco.numero) != 1 || novo.endereco.numero <= 0) {
        printf("Numero invalido. Digite novamente: ");
        while(getchar() != '\n');
    }
    
    printf("CEP: ");
    scanf(" %9[^\n]", novo.endereco.cep);
    
    *head = adicionarCliente(*head, novo);
    printf("\nCliente %s cadastrado com sucesso! ID: %d\n", novo.nome, novo.id);
}

void mostrarCliente(Cliente *head) {
    int id;
    printf("\n--- MOSTRAR CLIENTE ---\n");
    printf("Digite o ID do cliente: ");
    if (scanf("%d", &id) != 1) {
        printf("ID invalido.\n");
        while(getchar() != '\n');
        return;
    }
    
    Cliente *cliente = buscarCliente(head, id);
    imprimirCliente(cliente);

}

void editarCliente(Cliente *head) {
    int id, opcao_campo;
    printf("\n--- EDITAR CLIENTE ---\n");
    printf("Digite o ID do cliente a ser editado: ");
    if (scanf("%d", &id) != 1) {
        printf("ID invalido.\n");
        while(getchar() != '\n');
        return;
    }
    
    Cliente *cliente = buscarCliente(head, id);
    if (cliente == NULL) {
        printf("Cliente com ID %d nao encontrado.\n", id);
        return;
    }
    
    imprimirCliente(cliente);
    printf("\nQual campo deseja editar?\n");
    printf("1. Nome\n2. Idade\n3. Renda\n4. Situacao\n5. Endereco (Logradouro/Numero/CEP)\n");
    
    if (scanf("%d", &opcao_campo) != 1) {
        printf("Opcao invalida.\n");
        while(getchar() != '\n');
        return;
    }

    switch (opcao_campo) {
        case 1:
            printf("Novo Nome: ");
            scanf(" %99[^\n]", cliente->nome);
            break;
        case 2:
            printf("Nova Idade: ");
            while (scanf("%d", &cliente->idade) != 1 || cliente->idade <= 0) {
                printf("Idade invalida. Digite novamente: ");
                while(getchar() != '\n');
            }
            break;
        case 3:
            printf("Nova Renda: R$ ");
            while (scanf("%f", &cliente->renda) != 1 || cliente->renda < 0) {
                printf("Renda invalida. Digite novamente: R$ ");
                while(getchar() != '\n');
            }
            break;
        case 4: {
            int sit_op;
            printf("Nova Situacao (0=ATIVO, 1=INATIVO, 2=INADIMPLENTE): ");
            while (scanf("%d", &sit_op) != 1 || sit_op < 0 || sit_op > 2) {
                printf("Opcao invalida. Digite (0, 1 ou 2): ");
                while(getchar() != '\n');
            }
            cliente->situacao = (Situacao)sit_op;
            break;
        }
        case 5:
            printf("Novo Logradouro: ");
            scanf(" %99[^\n]", cliente->endereco.logradouro);
            printf("Novo Numero: ");
            while (scanf("%d", &cliente->endereco.numero) != 1 || cliente->endereco.numero <= 0) {
                printf("Numero invalido. Digite novamente: ");
                while(getchar() != '\n');
            }
            printf("Novo CEP: ");
            scanf(" %9[^\n]", cliente->endereco.cep);
            break;
        default:
            printf("Opcao de campo invalida.\n");
    }
    printf("\nCliente ID %d editado com sucesso!\n", id);
}

void excluirCliente(Cliente **head) {
    int id;
    printf("\n--- EXCLUIR CLIENTE ---\n");
    printf("Digite o ID do cliente a ser excluido: ");
    if (scanf("%d", &id) != 1) {
        printf("ID invalido.\n");
        while(getchar() != '\n');
        return;
    }
    
    Cliente *cliente_removido = buscarCliente(*head, id);
    if (cliente_removido == NULL) {
        printf("Cliente com ID %d nao encontrado.\n", id);
        return;
    }
    
    *head = removerCliente(*head, id);
    printf("\nCliente ID %d excluido com sucesso!\n", id);
}

void listarClientes(Cliente *head) {
    Cliente *atual = head;
    if (atual == NULL) {
        printf("\nNao ha clientes cadastrados.\n");
        return;
    }
    
    printf("\n--- LISTA DE TODOS OS CLIENTES ---\n");
    while (atual != NULL) {
        imprimirCliente(atual); 
        atual = atual->prox;
    }
    printf("--- FIM DA LISTA ---\n");
}

// =============================================================
// 6. MAIN
// =============================================================

int main() {
    setlocale(LC_ALL, "Portuguese"); // Permite acentos no console

    
    // Carrega dados do arquivo ao iniciar
    Cliente *lista = carregarDados();
    int opcao;

    
    do {

        printf("\n==================================\n");
        printf("       SISTEMA CRUD DE CLIENTES\n");
        printf("==================================\n");
        printf("1. Cadastrar Novo Cliente\n");
        printf("2. Mostrar Cliente por ID\n");
        printf("3. Editar Cliente por ID\n");
        printf("4. Excluir Cliente por ID\n");
        printf("5. Listar Todos os Clientes\n");
        printf("6. Sair (Salvar e Encerrar)\n");
        printf("----------------------------------\n");
        printf("Escolha uma opcao: ");
        
        if (scanf("%d", &opcao) != 1) {
            printf("Opcao invalida! Tente novamente.\n");
            while(getchar() != '\n'); // Limpa buffer
            opcao = 0; 
            continue;
        }
        limparTela();

        switch(opcao) {
            case 1: cadastrarCliente(&lista); break;
            case 2: mostrarCliente(lista); break;
            case 3: editarCliente(lista); break;
            case 4: excluirCliente(&lista); break;
            case 5: listarClientes(lista); break;
            case 6: printf("\nSalvando dados e encerrando...\n"); break;
            default: printf("\nOpcao nao reconhecida. Tente novamente.\n");
        }
    } while(opcao != 6);
    
    // Salva antes de sair
    salvarDados(lista);
    // Limpa a memoria RAM
    liberarLista(lista);
    
    return 0;
}