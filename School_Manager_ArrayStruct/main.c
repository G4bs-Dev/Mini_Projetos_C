#include <stdio.h>
#include <string.h>
#include <ctype.h> //usado para usar os toLower / toUpper

//criaçao da struct
typedef struct {
  char nome[50];
  float media, n1, n2;
} Aluno;

//prototipos das funções
void AddAlunos(Aluno *turma);
void AddNotas(Aluno *turma);
void ToDoMedia(Aluno *turma, int qtdAluno);
void ListarAlunos(Aluno *turma, int qtdAluno);
void BuscarAluno(Aluno *turma, int qtdAluno);
void AtualizarNota(Aluno *turma, int qtdAluno);
void RelatorioAprovacao(Aluno *turma, int qtdAluno);
void RelatorioMedia(Aluno *turma, int qtdAluno);

//Cleaners
void CleanLine(char *str);
void CleanBufferInput(void);

int main() {
  //struct
  Aluno turma[4];
  int UserResp = 0;
  int qtdAluno = 0;
  size_t CapacidadeTurma = sizeof(turma) / sizeof(turma[0]); //-> 4 / 1 = 4

  do{
    printf("++++++++++++++++++++++\n");
    printf("|   Menu Principal   |\n");
    printf("++++++++++++++++++++++\n");
    printf("(1) Adicionar um aluno\n");
    printf("(2) Listar todos os alunos\n");
    printf("(3) Buscar aluno por nome\n");
    printf("(4) Atualizar uma nota\n");
    printf("(5) Relatorio de aprovacao\n");
    printf("(6) Relatorio de Media geral\n");
    printf("(0) Sair\n");
    printf("Escolha uma opcao: ");
    scanf("%d", &UserResp);
    CleanBufferInput();//limpador de buffer

    if(UserResp == 1){
      if(qtdAluno < CapacidadeTurma){//funciona até a qtdAlunos < Capacidade de turma(4)
        AddAlunos(&turma[qtdAluno]);
        char resp;//variavel para pegar a resposta
        printf("Deseja adicionar as notas? (S/N)");
        scanf("%c", &resp);
        CleanBufferInput();
        resp = tolower(resp);//deixa o char minusculo para a validação
        if(resp == 's'){
          AddNotas(&turma[qtdAluno]);
          ToDoMedia(turma, qtdAluno + 1);
        }
        qtdAluno++;//aumenta a qtd de alunos
      }else{//caso QTD alunos for = CapacidadeTurma ele da como turma cheia 
          printf("Turma Cheia\n");
        }
    }else if(qtdAluno == 0){//verificação se tem aluno no sistema
      printf("Sem Alunos cadastrados!\n");
    }else if(qtdAluno > 0){//se tiver alunos no sistema ele deixa acessar as funções
      if(UserResp == 2){
        ListarAlunos(turma, qtdAluno);
      }else if(UserResp == 3){
        BuscarAluno(turma, qtdAluno);
      }else if(UserResp == 4){
        AtualizarNota(turma, qtdAluno);
      }else if(UserResp == 5){
        RelatorioAprovacao(turma, qtdAluno);
      }else if(UserResp == 6){
        RelatorioMedia(turma, qtdAluno);
      } 
    }
    else if(UserResp > 6 || UserResp < 0){//caso maior 6 ou menor que 0 ele da erro
      printf("Opcao invalida, Tente novamente!\n");
    }
  }while(UserResp != 0);//fim do loop

  return 0;
}

//Adicionar aluno na turma
void AddAlunos(Aluno *turma){
  printf("Nome do aluno: ");
  fgets(turma->nome, sizeof(turma->nome), stdin);
  CleanLine(turma->nome);//tira o ENTER da string
}

//adiciona notas aos alunos
void AddNotas(Aluno *turma){
  printf("Nota 1: ");
  scanf("%f", &turma->n1);
  CleanBufferInput();
  printf("Nota 2: ");
  scanf("%f", &turma->n2);
  CleanBufferInput();
}

//faz a media do aluno 
void ToDoMedia(Aluno *turma, int qtdAluno){
  for(int i = 0; i < qtdAluno; i++){
    turma[i].media = (turma[i].n1 + turma[i].n2) / 2;//logica da media
  }
}

//Listagem de Alunos 
void ListarAlunos(Aluno *turma, int qtdAluno){
  printf("------------------------\n");
  printf("|  Listagem de Alunos  |\n");
  printf("------------------------\n");
  printf("\n");
  for(int i = 0; i < qtdAluno; i++){
      printf("| %d* Aluno: %s |\n", i+1, turma[i].nome); //Mostra todos os alunos
  }
  printf("\n");
}

//Buscar Alunos no sistema
void BuscarAluno(Aluno *turma, int qtdAluno){
  int encontrou = 0;// break flag
  char buscarNome[50];//variavel para a comparação
  printf("Nome do aluno: ");
  fgets(buscarNome, sizeof(buscarNome), stdin);//input da var de comparação
  CleanLine(buscarNome);
  for(int i = 0; i < qtdAluno; i++){
    if(strcmp(buscarNome, turma[i].nome) == 0){//caso seja igual(true = 0)
      printf("| %d* %s |\n", i+1, turma[i].nome);
      printf("| Nota 1: %.1f |\n", turma[i].n1);
      printf("| Nota 2: %.1f |\n", turma[i].n2);
      printf("| Media: %.1f |\n", turma[i].media);
      encontrou = 1;//break flag
    }
  }
  if(encontrou == 0){
      printf("Nome digitado errado / Aluno nao cadastrado!\n");
    }
}

//Atualização de notas do sistema
void AtualizarNota(Aluno *turma, int qtdAluno){
  char buscarNome[50];//var para a comparação
  printf("Nome do aluno: ");
  fgets(buscarNome, sizeof(buscarNome), stdin);//input
  CleanLine(buscarNome);
  for(int i = 0; i < qtdAluno; i++){
    if(strcmp(buscarNome, turma[i].nome) == 0){//logica da comp
      printf("Aluno encontrado! \n");
      printf("Nota 1: ");
      scanf("%f", &turma[i].n1);//atualização das notas 
      CleanBufferInput();
      printf("Nota 2: ");
      scanf("%f", &turma[i].n2);//----------
      CleanBufferInput();
      ToDoMedia(turma, qtdAluno);//refaz a media 
      printf("Media alterada! \n");
      printf("Media: %.1f\n", turma[i].media);//mostra a media
    }else{
      printf("Aluno nao encontrado, tente novamente!\n");
    }
  }
}

//verificaçã de reprovacao ou aprovaçao
void RelatorioAprovacao(Aluno *turma, int qtdAluno){
  for(int i = 0; i < qtdAluno; i++){
    if(turma[i].media >= 6.0){//logica da verificação
      printf("%s -> Aprovado!\n", turma[i].nome);
    }else{
      printf("%s -> Reprovado!\n", turma[i].nome);
    }
  }
}

//relatorio para mostrar as medias
void RelatorioMedia(Aluno *turma, int qtdAluno){
  for(int i = 0; i < qtdAluno; i++){//laço para mostrar os dados 
    printf("Aluno: %s | Media: %.1f\n", turma[i].nome, turma[i].media);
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