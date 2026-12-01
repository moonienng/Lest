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
      printf("\n\t\t----------------------------- Cadastrar Equipamento -----------------------------");
      
     int cod = 0;
     char neq[11];
     while((cod < 1000) || (cod > 9999))
     {
     printf("\nDigite o Código Único de Cadastro:");
     res = scanf("%d",&cod);
     limpalimpa();
     while (res != 1)
    {
      printf("\nEntrada inválida. Tente novamente!");
      limpalimpa();
      res = VerificaTipo(scanf("%d", &cod));
    }
    if((cod < 1000) || (cod > 9999))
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
      printf("\nEsse código já existe. Tente um código diferente!");
     }
     pausar();
    break;
    case 2:
      printf("\n\t\t----------------------------- Registrar Incidente -----------------------------");
     int nui = 100, cdu, grv = 4;
     while(nui >99)
     {
      printf("\nDigite o Numero Unico de Identificação:");
      res = scanf("%d",&nui);
      limpalimpa();
      while (res != 1)
      {
        printf("\nEntrada inválida. Tente novamente!");
        limpalimpa();
        res = VerificaTipo(scanf("%d", &nui));
      }
      if(nui > 99)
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
          printf("\nEntrada inválida. Tente novamente!");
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
            printf("\nEntrada inválida. Tente novamente!");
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
          printf("\nEquipamento não encontrado. Tente novamente!");
        }
     }
     else
     {
        printf("\nO número informado já existe. Tente novamente");
     }
     pausar();
    break;
    case 3:
      printf("\n\t\t----------------------------- Consultar Equipamento e Incidente -----------------------------");
      int ceq;
      printf("\nInsira o Código do equipamento a ser consultado:");
      res = scanf("%d", &ceq);
      limpalimpa();
      while (res != 1)
      {
        printf("\nEntrada inválida. Tente novamente!");
        limpalimpa();
        res = VerificaTipo(scanf("%d", &ceq));
      }
      if(BuscaEQ(TH,ceq)!=NULL)
      {
        ConsultaEQ(TH,ceq,R);
      }
      else
      {
        printf("\nNão foi possível encontrar o equipamento informado. Tente novamente!");
      }
      pausar();
    break;
    case 4:
      printf("\n\t\t----------------------------- Listar todos os Incidentes -----------------------------");
      if(!ArvoreVazia(R))
      {
        ImprimeArvore(R->raiz);
      }
      else
      {
        printf("\nNão há incidentes para ser registrados");
      }
      pausar();
      break;
    case 5:
      printf("\n\t\t----------------------------- Excluir um Incidente -----------------------------");
      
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
          printf("\nEntrada inválida. Tente novamente!");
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
              printf("\nEntrada inválida. Tente novamente!");
              limpalimpa();
              res = VerificaTipo(scanf(" %c", &conf));
            }
            if(tolower(conf) == 's')
            {
              R -> raiz = ApagaIC(R,codd,TH); 
            }
            else
            {
              printf("\nOperação cancelada.");
            }
        }
        else
        {
          printf("\nNão foi possível encontrar o incidente. Tente novamente!");
        }
      }
      else 
      {
        printf("\nNão há incidentes para serem apagados.");
      }
     pausar();
    break;
    case 6:
      printf("\n\t\t----------------------------- Excluir um Equipamento -----------------------------");
      
     int codx;
     char conf;
     printf("\nDigite o código do equipamento:");
     res = scanf("%d",&codx);
     limpalimpa();
     while (res != 1)
    {
      printf("\nEntrada inválida. Tente novamente!");
      limpalimpa();
      res = VerificaTipo(scanf("%d", &codx));
    }
     EQ *apagado = BuscaEQ(TH,codx);
     if(apagado != NULL)
     {
      printf("\nCódigo do equipamento: %d",apagado->cui);
      puts(apagado->neq);
      printf("\nVocê tem certeza que deseja apagar o equipamento?[s/n]");
      res = scanf(" %c",&conf);
      limpalimpa();
      while (res != 1)
    {
      printf("\nEntrada inválida. Tente novamente!");
      limpalimpa();
      res = VerificaTipo(scanf(" %c", &conf));
    }
      if(tolower(conf) == 's')
      {
        ApagaEQ(R,TH,codx);
        printf("\nEquipamento deletado com sucesso!");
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
      printf("\n\t\t----------------------------- Encerrar Programa -----------------------------");
      
     printf("\nTem certeza que gostaria de sair?[s/n]:");
            res = scanf(" %c", &conf);
            limpalimpa();
            while (res != 1)
            {
              printf("\nEntrada inválida. Tente novamente!");
              limpalimpa();
              res = VerificaTipo(scanf(" %c", &conf));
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
                printf("\nAté mais!");
            }
            else
            {
                op = 13;
            }
            pausar();
            break;
    default:
      printf("\nOpção inválida. Tente novamente!");
    break;
  }
  //system("cls");
  }
  while(op!=7);
}
