#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Guilherme Caleffi Pellens Pereira - RGM 38400227
// Código testado no VS Code e Compilador Online Programiz


// estrutura com os dados do funcionário definindo seus atributos
typedef struct {
    int matricula;
    char nome[100];
    char cargo[100];
    float salario;
} Funcionario;

// estrutura do Nó da Árvore Binária de Pesquisa 
typedef struct No {
    Funcionario dado;
    struct No *esq, *dir;
} No;

//funções da Árvore
No* criarNo(Funcionario f) {
    No* novo = (No*)malloc(sizeof(No));
    if (novo) {
        novo->dado = f;
        novo->esq = novo->dir = NULL;
    }
    return novo;
}

// iunção que encontra o nó com o menor valor a partir de um nó inicial
No* encontrarMinimo(No* no) {
    No* atual = no; // começa a procurar pelo nó puxado
    //percorre a arvore pela esquerda procurando uma folha
    while (atual && atual->esq != NULL) 
        atual = atual->esq;
    return atual; // retorna o nó minimo
}

// insere um novo funcionário na árvore de forma ordenada pela matrícula
No* inserir(No* raiz, Funcionario f) {
    if (raiz == NULL) return criarNo(f); // caso base
    
    //se a matrícula for menor que a do nó atual, busca/insere na subárvore esquerda
    if (f.matricula < raiz->dado.matricula)
        raiz->esq = inserir(raiz->esq, f);
    else if (f.matricula > raiz->dado.matricula) //se for maior faz a mesma coisa pra direita
        raiz->dir = inserir(raiz->dir, f);
    else //se for igual informa erro
        printf("\nErro: Matricula %d ja cadastrada!", f.matricula); 
        
    return raiz; //retorna ponteiro para atualizar a arvore
}

// procura um funcionário na árvore através do número da matrícula
No* buscar(No* raiz, int matricula) {
    if (raiz == NULL || raiz->dado.matricula == matricula) //caso base
        return raiz;
    
    if (matricula < raiz->dado.matricula) //procura pela esquerda se a matricula for menor que o no atual
        return buscar(raiz->esq, matricula);
    
    return buscar(raiz->dir, matricula); //caso contrario procura apenas na direita
}

// remove um funcionário da árvore 
No* remover(No* raiz, int matricula) {
    if (raiz == NULL) return raiz; //caso base

    if (matricula < raiz->dado.matricula) // procura o nó desejado
        raiz->esq = remover(raiz->esq, matricula);
    else if (matricula > raiz->dado.matricula)
        raiz->dir = remover(raiz->dir, matricula);
    else { //ocorre a exclusão depois que o nó foi encontrado
        if (raiz->esq == NULL) { // nó com apenas 1 ou nenhum filho a direita
            No* temp = raiz->dir;
            free(raiz);
            return temp;
        } else if (raiz->dir == NULL) { // nó com apenas 1 ou nenhum filho a esquerda
            No* temp = raiz->esq;
            free(raiz);
            return temp;
        }
        No* temp = encontrarMinimo(raiz->dir);
        raiz->dado = temp->dado;
        raiz->dir = remover(raiz->dir, temp->dado.matricula);
    }
    return raiz;
}

// Percorre a árvore e exibe os funcionários em ordem crescente de matrícula
void listarInOrdem(No* raiz) {
    if (raiz != NULL) {
        listarInOrdem(raiz->esq);
        printf("\nMatricula: %d | Nome: %s | Cargo: %s | Salario: R$ %.2f", 
               raiz->dado.matricula, raiz->dado.nome, raiz->dado.cargo, raiz->dado.salario);
        listarInOrdem(raiz->dir);
    }
}

// Main

int main() {
    No* raiz = NULL;
    int opcao, matBusca;

    // menu principal
    do {
        printf("\n\nCadastro de Funcionário");
        printf("\n1. Inserir Funcionario");
        printf("\n2. Buscar por Matricula");
        printf("\n3. Atualizar Dados (Salario/Cargo)");
        printf("\n4. Remover Funcionario");
        printf("\n5. Listar Todos (Ordem de Matricula)");
        printf("\n0. Sair");
        printf("\nEscolha uma opcao: ");
        
        // tratando caso usuário insira letras
        if (scanf("%d", &opcao) != 1) {
            printf("\nErro: Digite apenas numeros.\n");
            while(getchar() != '\n'); // limpa o buffer
            opcao = -1;
            continue;
        }
        getchar(); // limpa o \n do menu

        switch(opcao) {
            case 1: {
                Funcionario f;
                printf("Matricula: "); scanf("%d", &f.matricula); getchar();
                
                printf("Nome: "); fgets(f.nome, 100, stdin); 
                f.nome[strcspn(f.nome, "\n")] = 0;
                
                printf("Cargo: "); fgets(f.cargo, 100, stdin); 
                f.cargo[strcspn(f.cargo, "\n")] = 0;
                
                printf("Salario: "); scanf("%f", &f.salario); getchar(); // impa caractere ou espaço extra
                
                raiz = inserir(raiz, f);
                break;
            }
            case 2: {
                printf("Digite a matricula para busca: "); scanf("%d", &matBusca); getchar();
                //chama a função de busca e armazena o endereço do nó encontrado em 'res'
                No* res = buscar(raiz, matBusca);
                // verifica se o ponteiro é valido
                if(res) 
                    printf("\nEncontrado:\nNome: %s | Cargo: %s | Salario: %.2f", res->dado.nome, res->dado.cargo, res->dado.salario);
                else //caso o retorno seja null informa quea matricula nao existe
                    printf("\nFuncionario nao encontrado.");
                break;
            }
            case 3: {
                //solicita e lê a matrícula do funcionário que será alterado
                printf("Matricula para atualizar: "); 
                scanf("%d", &matBusca); 
                getchar();
                
                //usa a função buscar para encontrar o nó na memória
                No* res = buscar(raiz, matBusca);
                //caso encontre o nó, pedirá os novos nomes
                if(res) {
                    printf("Novo Cargo: "); 
                    fgets(res->dado.cargo, 100, stdin); 
                    res->dado.cargo[strcspn(res->dado.cargo, "\n")] = 0;
                    
                    printf("Novo Salario: "); 
                    scanf("%f", &res->dado.salario);
                    getchar();
                    
                    printf("Dados atualizados!");
                } else { //caso seja null sera informado
                    printf("Nao encontrado.");
                }
                break;
            }
            case 4: {
                printf("Matricula para remover: "); scanf("%d", &matBusca); getchar();
                raiz = remover(raiz, matBusca); // passa atributos para função
                printf("Operacao realizada.");
                break;
            }
            case 5: {
                printf("\nLista de Funcionarios");
                listarInOrdem(raiz); // chama a função
                break;
            }
            case 0:
                printf("\nSaindo...\n");
                break;
            default:
                printf("\nOpcao invalida!");
        }
    } while(opcao != 0);

    return 0;
}