#include <stdio.h>
#include <string.h>

#define LIVROS 5
#define TAM_TITULO 60
#define TAM_AUTOR 40
#define SAIR 0

//struct Livro 
typedef struct {
    char titulo[TAM_TITULO];
    char autor[TAM_AUTOR];
    int ano;
    int exemplares;
    int emprestimos;
} Livro;

//prototipos das funções
void listarAcervo(const Livro acervo[], int n);
int BuscarTitulo(const Livro acervo[], int n, const char *buscarTitulo);
int registrarEmprestimo(Livro *l);
int atualizarExemplares(Livro *l, int quantidade);
void trocarLivros(Livro *a, Livro *b);
void ordenarPorEmprestimos(Livro acervo[], int n);
void calcularResumo(const Livro acervo[], int n, int *posMaior, int *qtdAlta, int *totalEmprestimos);
void exibirMenu(void);

//limpadores de buffer e de linha
void LimparLinha(char *str);
void limparEntrada(void);

int main(){
    //criação da variavel do tipo Livro(struct)
    Livro acervo[LIVROS] = {
        {"Dom Casmurro", "Machado de Assis", 1899, 3, 18},
        {"Vidas Secas", "Graciliano Ramos", 1938, 2, 7},
        {"O Cortico", "Aluisio Azevedo", 1890, 4, 10},
        {"Memorias Postumas de Bras Cubas", "Machado de Assis", 1881, 2, 11},
        {"Capitaes da Areia", "Jorge Amado", 1937, 5, 21}
    };
    char buscarTitulo[TAM_TITULO]; //criando uma variavel para fazer a busca na opcao 2
    int opcao = -1;
    int NumDigitado;
    int posicao;
    int quantidade;
    int posMaior;
    int qtdAlta;
    int totalEmprestimos;

    while(opcao != SAIR){ //enquanto a opção for diferente de 0 ele segue mostrando o menu
        exibirMenu();//função de exibir o menu
        NumDigitado = scanf("%d", &opcao);
        if(NumDigitado != 1){//verificacao caso nao seja um numero ele dará erro
            printf("Entrada invalida. Digite apenas numeros.\n");
            limparEntrada();
            opcao = -1;
        } else { //se for ele entra no menu
            limparEntrada();
            switch(opcao){ 
                case 1:
                    listarAcervo(acervo, LIVROS);//funcao de listar os livros 
                    break;
                case 2:
                    printf("Titulo que deseja emprestar: ");
                    fgets(buscarTitulo, TAM_TITULO, stdin);//pegando a busca do usuario 
                    LimparLinha(buscarTitulo);//fazendo o tratamento de buffer
                    posicao = BuscarTitulo(acervo, LIVROS, buscarTitulo); //a variavel posicao recebe o retorno da posicao da funcao
                    if(posicao == -1){//caso nao tenha o livro 
                        printf("Titulo nao encontrado.\n");
                    } else if(registrarEmprestimo(&acervo[posicao])){//caso tenha o livro
                        printf("Emprestimo registrado com sucesso: %s (%d).\n", acervo[posicao].titulo, acervo[posicao].emprestimos);
                    } else {
                        printf("Sem exemplares disponiveis.\n");
                    }
                    break;
                case 3:
                    printf("Titulo do livro: "); 
                    fgets(buscarTitulo, TAM_TITULO, stdin);//para atualizar, tem que buscar o titulo
                    LimparLinha(buscarTitulo);
                    posicao = BuscarTitulo(acervo, LIVROS, buscarTitulo);
                    if(posicao == -1){
                        printf("Titulo nao encontrado.\n");
                    } else {
                        printf("Quantidade (negativa para remover): ");//caso seja um numero negativo ele vai diminuir a qtd
                        scanf("%d", &quantidade);
                        limparEntrada();
                        if(atualizarExemplares(&acervo[posicao], quantidade)){
                            printf("Exemplares atualizados. Total agora: %d\n", acervo[posicao].exemplares);//faz a atualização
                        } else { //caso o usuario digite uma quantidade menor que a qtd dentro do acervo ele dará erro
                            printf("Operacao recusada: o total ficaria negativo.\n");
                        }
                    }
                    break;
                case 4:
                    ordenarPorEmprestimos(acervo, LIVROS);
                    listarAcervo(acervo, LIVROS);
                    break;
                case 5:
                    calcularResumo(acervo, LIVROS, &posMaior, &qtdAlta, &totalEmprestimos);
                    printf("\n-----------------------------------------------\n");//mostrando o resumo formatado para o usuario
                    printf("Livro com mais emprestimos: %s (%d)\n", acervo[posMaior].titulo, acervo[posMaior].emprestimos);
                    printf("Quantidade de livros com alta demanda: %d\n", qtdAlta);
                    printf("Total de emprestimos: %d\n", totalEmprestimos);
                    break;
                case SAIR://caso usuario digite 0 ou seja SAIR = 0, o programa é encerrado
                    printf("Encerrando o sistema...\n");
                    break;
                default:
                    printf("Opcao inexistente.\n");
                    break;
            }
        }
    }

    return 0;
}

//funcao de listar o acervo
void listarAcervo(const Livro acervo[], int n){
    int i = 0;
    printf("--------------------------------------------------\n");
    printf("                  LIVROS DO ACERVO                \n");
    printf("--------------------------------------------------\n");
    while(i < n){
        printf("Livro %d\n", i+1);
        printf("| Titulo: %s | Autor: %s | Ano: %d | Exemplares: %d | Quantidade de emprestimos: %d |\n",
               acervo[i].titulo, acervo[i].autor, acervo[i].ano, acervo[i].exemplares, acervo[i].emprestimos);
        printf("--------------------------------------------------\n");//fazendo a formatacao da lista
        i++;
    }
}

//funcao de busca 
int BuscarTitulo(const Livro acervo[], int n, const char *buscarTitulo){
    int i = 0;
    int posicao = -1;//a posicao ja começa negativa 
    while(i < n && posicao == -1){
        if(strcmp(buscarTitulo, acervo[i].titulo) == 0){
            posicao = i;
        }//caso nao encontre o livro a posicao fica como -1 
        i++;
    }
    return posicao;
}

//funcao de registrar emprestimo
int registrarEmprestimo(Livro *l){
    int registrado = 0;
    if(l->exemplares > 0){
        l->exemplares--;//diminui a qtd dentro do acervo
        l->emprestimos++;//aumenta o numero de emprestimo
        registrado = 1;
    }
    return registrado;
}

//funcao de atualizar a qtd de exemplares
int atualizarExemplares(Livro *l, int quantidade){
    int atualizado = 0;
    if(l->exemplares + quantidade >= 0){//caso for adicionar a qtd, ou diminuir a qtd
        l->exemplares += quantidade;
        atualizado = 1;
    }
    return atualizado;
}

//funcao para fazer a troca de livros
void trocarLivros(Livro *a, Livro *b){
    Livro temp = *a; //usa uma variavel temporaria para fazer a troca 
    *a = *b;
    *b = temp;
}

//funcao para ordenar os livros por emprestimos
void ordenarPorEmprestimos(Livro acervo[], int n){
    int i = 0;
    int j;
    int posMaior;
    while(i < n - 1){
        posMaior = i;//passa o numero de i para posMaior
        j = i + 1;
        while(j < n){
            if(acervo[j].emprestimos > acervo[posMaior].emprestimos){
                posMaior = j;//faz a troca da maior qtd de emprestimos
            }
            j++;
        }
        if(posMaior != i){
            trocarLivros(&acervo[i], &acervo[posMaior]);//faz a troca dos livros 
        }
        i++;
    }
}

//funcao para calcular o Resumo
void calcularResumo(const Livro acervo[], int n, int *posMaior, int *qtdAlta, int *totalEmprestimos){
    int i = 0;
    int maior = acervo[0].emprestimos;
    float altaDemanda;
    *posMaior = 0;
    *qtdAlta = 0;
    *totalEmprestimos = 0;
    while(i < n){
        *totalEmprestimos += acervo[i].emprestimos;//somatoria dos emprestimos
        if(acervo[i].emprestimos > maior){
            maior = acervo[i].emprestimos;//fazendo a logica para pegar o livro que tem mais emprestimos
            *posMaior = i;
        }
        if(acervo[i].exemplares > 0){
            altaDemanda = (float)acervo[i].emprestimos / acervo[i].exemplares; //caso tenha mais emprestimos que exemplares
            if(altaDemanda >= 5.0){
                (*qtdAlta)++;
            }
        }
        i++;
    }
}

//funcao de exibir menu
void exibirMenu(void){
    printf("\n===== BALCAO DE ATENDIMENTO =====\n");
    printf("1 - Listar acervo\n");
    printf("2 - Emprestar livro\n");
    printf("3 - Atualizar exemplares\n");
    printf("4 - Ranking de emprestimos\n");
    printf("5 - Resumo\n");
    printf("0 - Sair\n");
    printf("Opcao: ");
}

//funcoes de limpar linha e buffer
void LimparLinha(char *str){
    size_t tamanho = strlen(str);
    if(tamanho > 0 && str[tamanho-1] == '\n'){
        str[tamanho-1] = '\0';
    }
}

void limparEntrada(void){
    int c = getchar();
    while(c != '\n' && c != EOF){
        c = getchar();
    }
}