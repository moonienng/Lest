#ifndef BIB_LEST_H
#define BIB_LEST_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bib_struc.h"
#include "bib_hasharvre.h"

void CadastroEQ(int cod, char *codeq, EQ *TH[])
{
    EQ *novo = (EQ *) malloc(sizeof(EQ));
    novo->cui = cod;
    novo->INC = NULL;
    novo->prx = NULL;
    strcpy(novo->neq, codeq);
    InsereEq(novo, TH);
}

void CadastroIC(int nud, int cud, int gra, ABB *R, EQ *TH[])
{
    IC *novo = (IC *) malloc(sizeof(IC));
    novo->cui = cud;
    novo->grv = gra;
    novo->nui = nud;
    novo->esq = NULL;
    novo->dir = NULL;

    // ordem corrigida: raiz primeiro, depois o nó novo
    R->raiz = InsereFolha(R->raiz, novo);

    EQ *aux = BuscaEQ(TH, cud);
    if (aux == NULL) {
        printf("\nEquipamento %d não cadastrado.\n", cud);
        free(novo);
        return;
    }

    ICEQ *aux2 = (ICEQ *) malloc(sizeof(ICEQ));
    aux2->ni = nud;
    aux2->prox = aux->INC;
    aux->INC = aux2;
}

void ConsultaEQ(EQ *TH[], int cod, ABB *R)
{
    EQ *aux = BuscaEQ(TH, cod);
    if (aux != NULL) 
    {
        printf("\n%d", aux->cui);
        puts(aux->neq);
        int q = 0;
        ICEQ *aux2 = aux->INC; 
        while(aux2 != NULL)
        {
            aux2 = aux2->prox;
            q++;
        }
        printf("\nIncidentes relacionados:%d", q);
        if (aux->INC != NULL) 
        { 
            ICEQ *aux_inc = aux->INC; // 2\. Percorre a lista encadeada de IDs do equipamento 
            while (aux_inc != NULL) 
            {   // 3\. Busca o nó completo do incidente na Árvore Binária (ABB) 
                IC *incidente = BuscaNo(R->raiz, aux_inc->ni); // (ou aux\_inc->nui) 
                if (incidente != NULL) 
                { 
                    printf("\\n NUI: %02d | Gravidade: %d", incidente->nui, incidente->grv); 
                } 
                aux_inc = aux_inc->prox; // (ou aux\_inc->prx) 
                } 
        }
    }
    else
    {
         printf("\nEquipamento não encontrado.\n");
         return;
    }    
}
void ApagICEQ(EQ *TH[], int nui, ABB *R)
{
    IC *aux1 = BuscaNo(R->raiz,nui); // acha o incidente tratado
    EQ *aux2 = BuscaEQ(TH,aux1->cui); //acha o equipamento
    ICEQ *L = aux2 ->INC; //inicio da lista de incidente
    ICEQ *ant = NULL;
        while(L != NULL)
        {
            if(L -> ni ==  nui)
            {
                if(ant == NULL)
                {
                    aux2->INC = L->prox;
                }
                else
                {
                    ant ->  prox = L->prox;   
                }
                free(L);
                L=NULL;
            }
            else
            {   
                ant = L;
                L = L->prox;
            }
        }
}

IC* ApagaIC(ABB *R, int nud, EQ *TH[])
{
    if(!ArvoreVazia(R))
    {
        //apaga da lista
        ApagICEQ(TH,nud,R);
        
        //Apaga da árvore
        R->raiz = ApagaNo(R->raiz, nud);
        return R->raiz;
    }
    else
    {
        return NULL;
    }
}

void ApagaEQ(ABB *R, EQ *TH[], int cod)
{
    int pos = MetodoDivisao(cod);
    EQ *apagar = TH[pos]; //primeiro equipamento
    EQ *ant = NULL;

    //se livra dos incidentes

    EQ *eq = BuscaEQ(TH,cod);
    if(eq != NULL) //tem coisa
    {
        ICEQ *LEQ = eq->INC;
        while(LEQ != NULL)
        {
            ICEQ *aux = LEQ;

            R->raiz = ApagaNo(R->raiz,LEQ->ni);

            LEQ = LEQ->prox;
            free(aux);
        }
        eq->INC = NULL;
    }


    //se livra do equipamento
    while(apagar != NULL)
    {
        if(apagar->cui == cod) //achei
        {
            if(ant == NULL)
            {
                TH[pos] = apagar->prx;
            }
            else 
            {
                ant->prx = apagar->prx;
            }
            free(apagar);
            apagar = NULL;
        }
        else // não achou anda
        {
            ant = apagar;
            apagar = apagar->prx;
        }
    }

}

int VerificaTipo(int tipo)
{
    if (tipo > 0)
    {
        return 0;
    }
    return 1;
}

void limpalimpa(){
    int c;
    while( (c = fgetc(stdin)) != EOF && c != '\n' ){}
}

void pausar() 
{
    printf("\nPressione Enter para continuar...");
    fflush(stdout);   /* garante que a mensagem apareça antes da leitura */
    limpalimpa();  /* espera o Enter */
}

int codigoValido(int cod)
{
    if (cod >= 1000 && cod <= 9999)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

#endif