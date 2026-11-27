/*
    Nome: Gabriel Lopes Carvalho
      Ra: AQ3055761
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define LIMITE 6.0


//struct Nó
typedef struct No {
    char nome[50];
    float media;
    struct No *prox;
} No;

//Struct Lista
typedef struct{
    No *inicio;
}Lista;

//prototipos das funções
//criação das funções para criar nó e pra lista
No *criarNo(const char nome[], float media);
void liberarLista(No *inicio);

//funções das funções dentro do menu
void listarAlunos(const Lista *l);//usando const pq a funcao só vai ler
void buscarAluno(const Lista *l);
void atualizarNota(const Lista *l);
void RelatorioAprovadosEReprovados(const Lista *l, float limite);
void RelatorioMediaGeral(const Lista *l);
void MatricularNovoAluno(Lista *l);
void removerAluno(Lista *l);


//funções de limpeza
void CleanLine(char *str);
void CleanBufferInput(void);



int main(){
    No *a = criarNo("Ana Souza", 7.75f);//criação dos nós, com os argumentos
    No *b = criarNo("Bruno Lima", 5.25f);
    No *c = criarNo("Carla Dias", 9.25f);
    No *d = criarNo("Diego Lopes", 8.45f);
    No *e = criarNo("Elisa Rodrigues", 10.00f);

    if (a == NULL || b == NULL || c == NULL || d == NULL || e == NULL) {//testando pra ver se eles sao igual a NULL
        printf("Erro: memoria insuficiente.\n");
        return 1;
    }

    a->prox = b; //apontando para o proximo nó
    b->prox = c;
    c->prox = d;
    d->prox = e;

    Lista l; //criando a lista
    l.inicio = a; //aqui eu passo o nó a como o inicio da lista
    float limite = LIMITE; //variavel criada para usar em algumas funções
    int resp = 0;//resposta do usuario

    do{//sistema de loop

        printf("\n\n-------------------------------------\n");//menu visual para o usuario 
        printf("|    1 - Listar todos os alunos     |\n");
        printf("|    2 - Buscar aluno               |\n");
        printf("|    3 - Atualizar nota             |\n");
        printf("|    4 - Relatorio aprovacao        |\n");
        printf("|    5 - Relatorio media geral      |\n");
        printf("|    6 - Matricular novo aluno      |\n");
        printf("|    7 - Remover aluno por nome     |\n");
        printf("|    0 - Sair                       |\n");
        printf("-------------------------------------\n");
        printf("Opcao: ");
        scanf("%d", &resp);
        CleanBufferInput();//faz a limpeza de entrada
        
        switch(resp){//sistema de switch dependendo da resposta do usuario
            case 1:
                listarAlunos(&l);
                break;
            case 2:
                buscarAluno(&l);
                break;
            case 3:
                atualizarNota(&l);
                break;
            case 4:
                RelatorioAprovadosEReprovados(&l, limite);
                break;
            case 5:
                RelatorioMediaGeral(&l);
                break;
            case 6:
                MatricularNovoAluno(&l);
                break;
            case 7:
                removerAluno(&l);
                break;
            case 0:
                printf("Finalizando Sistema...\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }
    }while(resp != 0);

    liberarLista(l.inicio);//faz a limpeza da memoria em relação aos nós
    l.inicio = NULL;//pega o primeiro e da null pra ele 
    return 0;
}

No *criarNo(const char nome[], float media){//funcao de criacao de nó
    No *novo = (No *) malloc(sizeof(No));//aloca a memoria necessaria por struct
    if(novo != NULL){ //testa se aquele nó esta vazio
        strcpy(novo->nome, nome);//se estiver ele copia para o atributo do novo nó
        novo->media = media;
        novo->prox = NULL;//->limpa o prox nó
    }
    return novo;
}

void liberarLista(No *inicio){//função para liberar a lista
    No *p = inicio; //criando um ponteiro pra pegar o inicio
    No *proximo;
    while(p != NULL){//logica para limpar todos os espaços
        proximo = p->prox;
        free(p); //faz a limpeza
        p = proximo;
    }
}

void listarAlunos(const Lista *l){ //funcao para listar os alunos do sistema
    printf("-----------------------\n");
    printf("|   LISTA DE ALUNOS   |\n");
    printf("-----------------------\n");
    printf("\n|   Nome    |   Media   |\n");
    No *p = l->inicio; //pegando o inicio
    while(p != NULL){ //testando pra ver se é diferente de NULL
        printf("| %s | %.1f |\n", p->nome, p->media); //printa na tela para o usuario 
        p = p->prox;
    }
}

void buscarAluno(const Lista *l){
    No *p = l->inicio;
    char buscarNome[20]; //cria uma variavel para buscar
    int encontrado = 0;//criacao de flag
    printf("-----------------------\n");
    printf("|    BUSCAR  ALUNO    |\n");
    printf("-----------------------\n");
    printf("Pesquisar Aluno: \n");
    printf("Nome: ");
    fgets(buscarNome, sizeof(buscarNome), stdin);
    CleanLine(buscarNome); //limpeza do enter

    while(p != NULL && encontrado == 0){ //logica de loop com flag
        if(strcmp(p->nome, buscarNome) == 0){ //faz a comparação
            printf("\nAluno encontrado!\n\n");
            encontrado = 1;//flag aciona
            printf("| %s | %.1f |\n", p->nome, p->media);
        }
        p = p->prox; //p recebe o prox ponteiro(localizacao)
    }
    if(encontrado == 0){ //caso nao encontre
        printf("\nAluno nao encontrado!\n");
    }
}


void atualizarNota(const Lista *l){//funcao de atualizar a lista
    No *p = l->inicio;
    float p1 = 0;
    float p2 = 0;//criacao de duas variaveis
    char buscarNome[20];
    int encontrado = 0;//criacao de flag
    printf("---------------------------\n");
    printf("|   ATUALIZACAO DE NOTA   |\n");
    printf("---------------------------\n");
    printf("Pesquisar Aluno: \n");
    printf("Nome: ");
    fgets(buscarNome, sizeof(buscarNome), stdin);
    CleanLine(buscarNome);

    while(p != NULL && encontrado == 0){
        if(strcmp(p->nome, buscarNome) == 0){ 
            printf("\nAluno encontrado!\n\n");
            printf("Nota da P1: ");//pega a n1 e a n2
            scanf("%f", &p1);
            CleanBufferInput();//faz a limpeza de buffer
            printf("Nota da P2: ");
            scanf("%f", &p2);
            CleanBufferInput();
            p->media = (p1+p2)/2;//recalcula a media
            printf("Media do(a) aluno(a) %s atualizada!\n", p->nome);
            encontrado = 1;//flag
        }
        p = p->prox;//passa pro prox
    }
    if(encontrado == 0){//caso nao encontre
        printf("\nAluno nao encontrado!\n");
    }
}

void RelatorioAprovadosEReprovados(const Lista *l, float limite){//funcao para mostrar os aprovados e os reprovados 
    printf("-------------------------------\n");
    printf("|   RELATORIO DE APROVACOES   |\n");
    printf("-------------------------------\n");
    No *p = l->inicio;
    printf("Aprovados: \n");
    while(p != NULL){
        if(p->media >= limite){ //media estiver acima ou igual a limte(6) -> aprovado
            printf("%s | %.2f\n", p->nome, p->media);
        }
        p = p->prox;
    }

    printf("Reprovados: \n");
    p = l->inicio;
    while(p != NULL){
        if(p->media < limite){//media abaixo de 6 -> reprovado
            printf("%s | %.2f\n", p->nome, p->media);
        }
        p = p->prox;
    }
}

void RelatorioMediaGeral(const Lista *l){//funcao para mostrar a media geral da turma
    printf("--------------------------------\n");
    printf("|   RELATORIO DA MEDIA GERAL   |\n");
    printf("--------------------------------\n");
    No *p = l->inicio;
    int qtd = 0;
    float soma = 0;
    float mediaGeral = 0; //criacao das variaveis necessarias

    while(p != NULL){
        soma = soma + p->media;//pegar o total
        qtd++; //qtd para usar para fazer a divisao
        p = p->prox;
    }

    mediaGeral = soma / qtd;//calculando a media geral
    printf("A Media geral da sala: %.1f\n", mediaGeral);
}

void MatricularNovoAluno(Lista *l){//funcao de add aluno
    char nome[50];
    float media = 0;
    float p1 = 0;
    float p2 = 0;//criacao das variaveis

    printf("Nome do aluno: ");
    fgets(nome, sizeof(nome), stdin);
    CleanLine(nome);//limpa enter
    printf("P1: ");
    scanf("%f", &p1);
    CleanBufferInput();//limpa buffer
    printf("P2: ");
    scanf("%f", &p2);
    CleanBufferInput();

    media = (p1+p2) / 2;//faz a media

    No *novo = criarNo(nome, media);//cria um nó
    if(novo == NULL){ //testa se ele nao esta vazio
        printf("Erro: memoria insuficiente.\n");
        return;
    }

    if(l->inicio == NULL){// se a estiver lista vazia -> o novo vira o primeiro
        l->inicio = novo;
    } else {// senão, se estiver com alunos -> anda até o último e liga
        No *atual = l->inicio;
        while(atual->prox != NULL){//logica para andar os nós
            atual = atual->prox;//pega a posicao quando chegar a NULL
        }
        atual->prox = novo; //novo vai ser alocado onde esta NULL
    }
}

void removerAluno(Lista *l){//funcao de remover aluno
    char nome[20];//pega o nome
    printf("--------------------------------\n");
    printf("|         REMOVER ALUNO        |\n");
    printf("--------------------------------\n");
    printf("Nome do aluno: ");
    fgets(nome, sizeof(nome), stdin);
    CleanLine(nome);//faz a limpeza do enter

    No *atual = l->inicio;//cria o nó 
    No *anterior = NULL; //cria um nó vazio 
    int removido = 0;

    while(atual != NULL && removido == 0){//logica de loop com flag
        if(strcmp(atual->nome, nome) == 0){//compara string
            if(anterior == NULL){//caso para o primeiro nó
                l->inicio = atual->prox;
            }else{//se nao estiver null ele recebe o estado de "atual"
                anterior->prox = atual->prox;
            }
            free(atual);//limpa o "atual"
            removido = 1; //flag aciona
        }else{//caso a string no seja igual
            anterior = atual;
            atual = atual->prox;
        }
    }
    
    if(removido == 1){//testa se foi removido por causa da flag
        printf("Aluno removido!\n");
    }else{
        printf("Aluno nao encontrado!\n");
    }
}

//funções de limpeza
void CleanLine(char *str){
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}
void CleanBufferInput(void){
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}