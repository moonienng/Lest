#ifndef BIB_HASHARVRE_H
#define BIB_HASHARVRE_H
#include <stdio.h>
#include <stdlib.h>
#include "bib_struc.h"

// FUNÇÕES DE ÁRVORE
ABB* IniciaArvore()
{
    ABB *R = (ABB*) malloc(sizeof(ABB));
    R->raiz = NULL;
    return R;
}

int ArvoreVazia(ABB *R)
{
    if(R->raiz == NULL)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

IC* InsereFolha(IC *R, IC *novo)
{
    if (R == NULL)
        return novo;

    if (novo->nui > R->nui)
        R->esq = InsereFolha(R->esq, novo);
    else
        R->dir = InsereFolha(R->dir, novo);

    return R;
}

IC* BuscaNo(IC *aux, int nui) 
{ 
    if (aux == NULL) 
    { 
        return NULL; //não tem nó
    }
    else 
    {
        if(aux->nui > nui)
        {
            return BuscaNo(aux->dir, nui);
        }
        else if(aux->nui < nui)
        {
            return BuscaNo(aux->esq, nui);
        }
        else
        {
            return aux;
        }
    }
}

IC* ApagaNo(IC *aux, int cod) 
{ 
    if (aux == NULL) 
    { 
        printf("\\nNão foi possível localizar o incidente."); 
        return NULL;
    }  
    if (cod > aux->nui) 
    { 
        aux->esq = ApagaNo(aux->esq, cod); 
    } 
    else if (cod < aux->nui) 
    { 
        aux->dir = ApagaNo(aux->dir, cod); 
    } 
    else 
    {  
        if ((aux->esq == NULL) && (aux->dir == NULL)) 
        { 
            free(aux); 
            return NULL;  
        } 
        else if (aux->esq == NULL) 
        { 
            IC *aux2 = aux->dir; 
            free(aux); 
            return aux2;  
        }
            else if (aux->dir == NULL) 
            { 
                IC *aux2 = aux->esq; 
                free(aux); 
                return aux2; 
            } 
            else 
            {
                IC *aux2 = aux->dir; 
                while (aux2->esq != NULL)  
                { 
                    aux2 = aux2->esq; 
                } 
                aux->nui = aux2->nui; 
                aux->cui = aux2->cui; 
                aux->grv = aux2->grv;
                aux->dir = ApagaNo(aux->dir, aux2->nui); 
            } 
        } 
        return aux; 
}

void ImprimeArvore(IC *pai)
{
    if(pai != NULL)
    {
        if(pai->dir !=NULL)
        {
            ImprimeArvore(pai->dir);
        }
        printf("\nNúmero único de identificação: %d",pai->nui);
        printf("\nEquipamento: %d",pai->cui);
        printf("\nGravidade do incidente: %d",pai->grv);
        if(pai->esq != NULL)
        {
            ImprimeArvore(pai->esq);
        }
    } 
}

void XapiscaArvore (IC *R)
{
    if (R != NULL) 
    { 
        // 1\. Visita e desaloque a subárvore esquerda 
        XapiscaArvore(R->esq); 
        // 2\. Visita e desaloque a subárvore direita 
        XapiscaArvore(R->dir); 
        // 3\. Libera o nó atual por último 
        free(R); 
    }
}
// FUNÇÕES TH
int MetodoDivisao(int cod)
{
    return cod % M;
}

void InsereEq(EQ *novo, EQ *TH[])
{
    int pos = MetodoDivisao(novo->cui);
    novo->prx = TH[pos];
    TH[pos] = novo;
}

void IniciaTH(EQ *TH[])
{
    for (int i = 0; i < M; i++)
        TH[i] = NULL;
}

EQ* BuscaEQ(EQ *TH[], int cod)
{
    int pos = MetodoDivisao(cod);
    EQ *aux = TH[pos];
    while (aux != NULL) {
        if (aux->cui == cod)
            return aux;
        aux = aux->prx;
    }
    return NULL;
}

void XapiscaTabela(EQ *TH[])
{
    for(int i = 0; i < M; i++)
    {
        EQ *eq = TH[i]; 
        while (eq != NULL) 
        { 
            EQ *temp_eq = eq; // Libera a lista encadeada de incidentes do equipamento 
            ICEQ *inc = eq->INC; 
            while (inc != NULL) 
            { 
                ICEQ *temp_inc = inc; 
                inc = inc->prox; // (verifique no seu código se é 'prox' ou 'prx') 
                free(temp_inc); 
            } 
            eq = eq->prx; // Avança para o próximo equipamento no balde 
            free(temp_eq); // Libera o equipamento atual 
            } 
            TH[i] = NULL; // Deixa o ponteiro da Hash limpo
    }
}
#endif