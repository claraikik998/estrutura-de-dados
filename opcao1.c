#include <stdio.h>
#include <stdlib.h>
void menu(){
    printf("1-novo contato\n");
    printf("2-exibir contatos\n");
    printf("3-salvar do arquivo\n");
    printf("0-sair\n");
}
typedef struct{
    char nome[128];
    char telefone[32];
}contato;

void novocontato(contato *pessoa);
void exibircontatos(FILE *arquivo);
void salvar(contato *pessoa, FILE *arquivo);


 int main(){
  contato *pessoa;
  pessoa = malloc(sizeof(contato));  //resverva um espeço na memoria do tamanho de contato
  
  FILE *arquivo;
  arquivo = fopen("contatos.csv","a+");  //"a+"
  if(arquivo == NULL){                                     //verefico se o arquivo ja exite no incio do programa 
    printf("arquivo ainda nao possui contatos\n");
    return 1;
  }

  int op= -1;
  while(op != 0){

  menu();         //chamando meu menu
  printf("escolha uma opcao:\n");
  scanf("%d", &op);

    switch (op){
      case 0:
       printf("encerrando agenda.\n");
      break;
      case 1:
       novocontato(pessoa);
      break;
      case 2:
       exibircontatos(arquivo);
      break;
      case 3:
       salvar(pessoa, arquivo);
      break;
      default:
       printf("opcao invalida\n");
    }
  }

  free(pessoa);
  fclose(arquivo);
  return 0;
}
void novocontato(contato *pessoa){
    printf("digite seu nome:\n");
    scanf(" %[^\n]", pessoa->nome);   //pessoa->nome

   printf("digite seu numero de telefone:\nEX: (DDD)XXXXX-XXXX\n");
   scanf("%s", pessoa->telefone);

 }

void exibircontatos(FILE *arquivo){

    char nome[128];
    char telefone[32];
    int encontrou = 0;

    rewind(arquivo);

    while (fscanf(arquivo, " %127[^,],%31[^\n]", nome, telefone) == 2){
        encontrou = 1;
        printf("Nome: %s\n", nome);
        printf("Telefone: %s\n\n", telefone);
    }

    if (encontrou == 0){
        printf("Nenhum contato cadastrado\n");
    }
}
 
 void salvar(contato *pessoa, FILE *arquivo){
   fprintf(arquivo,"%s,%s\n",pessoa->nome,pessoa->telefone);
   printf("contato salvo com sucesso.\n");
   }