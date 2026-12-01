#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <ctype.h>

#include "bib_struc.h"
#include "bib_hasharvre.h"
#include "bib_lest.h"

int main()
{
  setlocale(LC_ALL,"");
  EQ *TH[M];
  IniciaTH(TH);
  ABB *R = IniciaArvore();
  int op;
  int res = 0;
  do
  {
    printf("\n--------------------- MENU PRINCIPAL ---------------------\n");
    printf("1 - Cadastrar Equipamento\n");
    printf("2 - Registrar Incidente\n");
    printf("3 - Consultar Equipamento e Incidente\n");
    printf("4 - Listar todos os Incidentes\n");
    printf("5 - Excluir um Incidente\n");
    printf("6 - Excluir um Equipamento\n");
    printf("7 - Encerrar Programa\n");
    printf("----------------------------------------------------------\n");
    printf("\nDigite a opção desejada:");

    res = scanf("%d",&op);
    limpalimpa();
    while (res != 1)
    {
      printf("\nEntrada inválida. Tente novamente!");
      limpalimpa();
      res = VerificaTipo(scanf("%d", &op));
    }
  switch (op)
  {
    case 1:
      printf("----------------------------- Cadastrar Equipamento -----------------------------");
      /*
        1. Recebe o código único de identificação
          1.1 Verifica se o código já existe
          -> se sim, informe que já existe e encerre o case 1
          -> se não, continue
        2. Recebe o nome do equipamento
        3. Cria um novo equipamento
        4. Cálcula qual a posição que o equipamento vai ser inserido
        5. Insere na posição correta
          5.1 Verifique se a posição está vazia
            -> se sim, crie uma lista e insira o novo equipamento na primeira posição
            -> se não, insira na ultima posição
      */
     int cod = 0;
     char neq[11];
     while((cod <= 1000) || (cod >= 9999))
     {
     printf("\nDigite o Código Único de Cadastro:");
     res = scanf("%d",&cod); //le codigo
     limpalimpa();
     while (res != 1)
    {
      printf("Entrada inválida. Tente novamente!");
      limpalimpa();
      res = VerificaTipo(scanf("%d", &cod));
    }
    if((cod <= 1000) || (cod >= 9999))
    {
      printf("\nFormato de código incorreto");
    }
    }
     if(BuscaEQ(TH, cod)==NULL)
     {
        printf("\nDigite o nome do equipamento:");
        fgets(neq, sizeof(neq), stdin);
        fflush(stdin);
        CadastroEQ(cod,neq,TH);
        printf("\nCadastro Realizado!");
     }
     else
     {
      printf("Esse código já existe. Tente um código diferente!");
     }
     pausar();
    break;
    case 2:
      printf("----------------------------- Registrar Incidente -----------------------------");
      /*
        1. Recebe o número unico de identificação
          TODO: 1.1 Verifica se o código já existe
          -> se sim, informe que já existe e pergunte se deseja criar um novo incidente
            -> se sim, volte a 1
            -> se não, encerre o case 2
          -> se não, continue
        2. Recebe o código do incidente
          TODO: 2.1. Verifica se o código do incidente existe
          -> se não existir informe o usuário e encerre o resto da operação para que ele crie um equipamento
          -> se existir exiba as informações do equipamento e peça a confirmação se é isso mesmo que ele quer
            -> se não, peça novamente o código do incidente
            -> se sim, conttinue.
        3. Recebe a gravidade do incidente
        4. Cria um novo incidente
        5. Insere o incidente na ABB
      */
     int nui = 100, cdu, grv = 4;
     while(nui >99)
     {
      printf("\nDigite o Numero Unico de Identificação:");
      res = scanf("%d",&nui);
      limpalimpa();
      while (res != 1)
      {
        printf("Entrada inválida. Tente novamente!");
        limpalimpa();
        res = VerificaTipo(scanf("%d", &nui));
      }
      if(cod>99)
      {
        printf("\nFormato de número de identificação incorreto.");
      }
     }
     
     if(BuscaNo(R->raiz, nui) == NULL)
     {
        printf("\nDigite o Código do Equipamento:");
        res = scanf("%d",&cdu);
        limpalimpa();
        while (res != 1)
        {
          printf("Entrada inválida. Tente novamente!");
          limpalimpa();
          res = VerificaTipo(scanf("%d", &cdu));
        }
        if(BuscaEQ(TH,cdu)!=NULL)
        {
          while((grv >3) || (grv < 1))
          {
          printf("\nDigite a gravidade do incidente:");
          res = scanf("%d",&grv);
          limpalimpa();
          while (res != 1)
          {
            printf("Entrada inválida. Tente novamente!");
            limpalimpa();
            res = VerificaTipo(scanf("%d", &grv));
          }
          if((grv >3) || (grv < 1))
          {
            printf("\nA gravidade deve estar entre 1 e 3");
          }
        }
            CadastroIC(nui,cdu,grv,R,TH);
          printf("\n Cadastro Realizado!");
        }
        else
        {
          printf("Equipamento não encontrado. Tente novamente!");
        }
     }
     else
     {
        printf("O número informado já existe. Tente novamente");
     }
     pausar();
    break;
    case 3:
      printf("----------------------------- Consultar Equipamento e Incidente -----------------------------");
      int ceq;
      printf("\nInsira o Código do equipamento a ser consultado:");
      res = scanf("%d", &ceq);
      limpalimpa();
      while (res != 1)
      {
        printf("Entrada inválida. Tente novamente!");
        limpalimpa();
        res = VerificaTipo(scanf("%d", &ceq));
      }
      if(BuscaEQ(TH,ceq)!=NULL)
      {
        ConsultaEQ(TH,ceq,R);
      }
      else
      {
        printf("Não foi possível encontrar o equipamento informado. Tente novamente!");
      }
      pausar();
    break;
    case 4:
      printf("----------------------------- Listar todos os Incidentes -----------------------------");
      if(!ArvoreVazia(R))
      {
        ImprimeArvore(R->raiz);
      }
      else
      {
        printf("Não há incidentes para ser registrados");
      }
      pausar();
      break;
    case 5:
      printf("----------------------------- Excluir um Incidente -----------------------------");
      /*
        1. Recebe o número de identificação do incidente
          1.1 Verifica se o número existe
          -> se não, exibe uma mensagem de erro e encerra case 5
          -> se sim, continue
        2. Exibe o incidente
        3. Recebe confirmação
          -> se não, exibe mensagem e encerra case 5
          -> se sim, continue
        4. Exclui o incidente
      */
      if(!ArvoreVazia(R))
      {
        IC *aux = R->raiz;
        int codd;
        char conf;
        printf("\nDigite o número de identificação do incidente:");
        res = scanf("%d",&codd);
        limpalimpa();
        while (res != 1)
        {
          printf("Entrada inválida. Tente novamente!");
          limpalimpa();
          res = VerificaTipo(scanf("%d", &codd));
        }
        aux = BuscaNo(aux,codd);
        if(aux!=NULL)
        {
            printf("\nNúmero único de identificação: %d",aux->nui);
            printf("\nEquipamento: %d",aux->cui);
            printf("\nGravidade do incidente: %d",aux->grv);
            printf("\nVocê tem certeza de que deseja deletar este item?[s/n]");
            res = scanf(" %c",&conf);
            limpalimpa();
            while (res != 1)
            {
              printf("Entrada inválida. Tente novamente!");
              limpalimpa();
              res = VerificaTipo(scanf(" %c", &conf));
            }
            if(tolower(conf) == 's')
            {
              R -> raiz = ApagaIC(R,codd,TH); //apaga da árvore
            }
            else
            {
              printf("\nOperação cancelada.");
            }
        }
        else
        {
          printf("Não foi possível encontrar o incidente. Tente novamente!");
        }
      }
      else 
      {
        printf("\nNão há incidentes para serem apagados.");
      }
     pausar();
    break;
    case 6:
      printf("----------------------------- Excluir um Equipamento -----------------------------");
      /*
        1. Recebe um código de identificação
          1.1 Verifique se o código existe
            -> se sim, exiba o equipamento e o número de incidentes vinculados e peça confirmação
              -> se não, encerre o case 6
              -> se sim, continue
            -> se não, exiba erro e encerre o case 6;
        2. Exclua da árvore todos os incidentes com o código vinculado
        3. Exclua o Equipamento
      */
     int codx;
     char conf;
     printf("Digite o código do equipamento:");
     res = scanf("%d",&codx);
     limpalimpa();
     while (res != 1)
    {
      printf("Entrada inválida. Tente novamente!");
      limpalimpa();
      res = VerificaTipo(scanf("%d", &codx));
    }
     EQ *apagado = BuscaEQ(TH,codx);
     if(apagado != NULL)
     {
      printf("\nCódigo do equipamento: %d",apagado->cui);
      puts(apagado->neq);
      printf("Você tem certeza que deseja apagar o equipamento?[s/n]");
      res = scanf(" %c",&conf);
      limpalimpa();
      while (res != 1)
    {
      printf("Entrada inválida. Tente novamente!");
      limpalimpa();
      res = VerificaTipo(scanf("%d", &conf));
    }
      if(tolower(conf) == 's')
      {
        ApagaEQ(R,TH,codx);
        printf("Equipamento deletado com sucesso!");
      }
      else
      {
        printf("\nOperação cancelada");
      }
     }
     else
     {
      printf("\nEquipamento não encontrado.");
     }
     pausar();
    break;
    case 7:
      printf("----------------------------- Encerrar Programa -----------------------------");
      /*
        1. Recebe confirmação
          -> se não, insere 0 em op e encerra case 7
          -> se sim, continue
        2. Apaga equipamentos (Apagar um equipamento vai apagar todos os incidentes relacionados)
        3. Libera listas
        4. Libera ABB
      */
     printf("Tem certeza que gostaria de sair?[s/n]:");
            res = scanf(" %c", &conf);
            limpalimpa();
            while (res != 1)
            {
              printf("Entrada inválida. Tente novamente!");
              limpalimpa();
              res = VerificaTipo(scanf("%d", &conf));
            }
            if (tolower(conf) == 's')
            {
              if(!ArvoreVazia(R))
              {
                XapiscaArvore(R->raiz);
                R->raiz = NULL;
              }
                free(R);
                XapiscaTabela(TH);
                printf("Até mais!");
            }
            else
            {
                op = 13;
            }
            pausar();
            break;
    default:
      printf("Opção inválida. Tente novamente!");
    break;
  }
  }
  while(op!=7);
}
