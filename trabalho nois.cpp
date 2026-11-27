#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int numero;
    char categoria[30];
    float diaria;
    int ocupado;
} Quarto;

typedef struct {
    int codigo;
    char nome[50];
    char contato[20];
} Hospede;

typedef struct {
    int codigo;
    int hospede;
    int quarto;
    int diarias;
    float valor;
    int status;
} Reserva;

Quarto *q = NULL;
Hospede *h = NULL;
Reserva *r = NULL;

int nq = 0, nh = 0, nr = 0;
int codigoReserva = 1;

// Procurar quarto
int procurarQuarto(int numero) {
    int i;
    for (i = 0; i < nq; i++) {
        if (q[i].numero == numero)
            return i;
    }
    return -1;
}

// Procurar hospede
int procurarHospede(int codigo) {
    int i;
    for (i = 0; i < nh; i++) {
        if (h[i].codigo == codigo)
            return i;
    }
    return -1;
}

// Cadastrar quarto
void cadastrarQuarto() {
    Quarto *temp;
    int numero;

    printf("\nNumero do quarto: ");
    scanf("%d", &numero);

    if (procurarQuarto(numero) != -1) {
        printf("Quarto ja cadastrado!\n");
        return;
    }

    temp = (Quarto*) realloc(q, (nq + 1) * sizeof(Quarto));

    if (temp == NULL) {
        printf("Erro de memoria!\n");
        return;
    }

    q = temp;
    q[nq].numero = numero;

    printf("Categoria: ");
    scanf(" %29[^\n]", q[nq].categoria);

    printf("Valor da diaria: ");
    scanf("%f", &q[nq].diaria);

    if (q[nq].diaria <= 0) {
        printf("Valor invalido!\n");
        return;
    }

    q[nq].ocupado = 0;
    nq++;

    printf("Quarto cadastrado!\n");
}

// Listar quartos
void listarQuartos() {
    int i;

    if (nq == 0) {
        printf("Nenhum quarto cadastrado!\n");
        return;
    }

    for (i = 0; i < nq; i++) {
        printf("\nQuarto: %d", q[i].numero);
        printf("\nCategoria: %s", q[i].categoria);
        printf("\nDiaria: R$ %.2f", q[i].diaria);
        printf("\nSituacao: %s\n",
            q[i].ocupado ? "Ocupado" : "Disponivel");
    }
}

// Pesquisar quarto
void pesquisarQuarto() {
    int numero, pos;

    printf("Numero do quarto: ");
    scanf("%d", &numero);

    pos = procurarQuarto(numero);

    if (pos == -1)
        printf("Quarto nao encontrado!\n");
    else {
        printf("Categoria: %s\n", q[pos].categoria);
        printf("Diaria: R$ %.2f\n", q[pos].diaria);
    }
}

// Editar quarto
void editarQuarto() {
    int numero, pos;
    float diaria;

    printf("Numero do quarto: ");
    scanf("%d", &numero);

    pos = procurarQuarto(numero);

    if (pos == -1 || q[pos].ocupado) {
        printf("Quarto nao encontrado ou ocupado!\n");
        return;
    }

    printf("Nova categoria: ");
    scanf(" %29[^\n]", q[pos].categoria);

    printf("Nova diaria: ");
    scanf("%f", &diaria);

    if (diaria <= 0) {
        printf("Valor invalido!\n");
        return;
    }

    q[pos].diaria = diaria;
    printf("Quarto atualizado!\n");
}

// Excluir quarto
void excluirQuarto() {
    int numero, pos, i;
    Quarto *temp;

    printf("Numero do quarto: ");
    scanf("%d", &numero);

    pos = procurarQuarto(numero);

    if (pos == -1) {
        printf("Quarto nao encontrado!\n");
        return;
    }

    if (q[pos].ocupado) {
        printf("Quarto ocupado!\n");
        return;
    }

    for (i = 0; i < nr; i++) {
        if (r[i].quarto == numero && r[i].status != 2) {
            printf("Quarto possui reserva ativa!\n");
            return;
        }
    }

    for (i = pos; i < nq - 1; i++)
        q[i] = q[i + 1];

    nq--;

    if (nq == 0) {
        free(q);
        q = NULL;
    } else {
        temp = (Quarto*) realloc(q, nq * sizeof(Quarto));
        if (temp != NULL)
            q = temp;
    }

    printf("Quarto excluido!\n");
}

// Cadastrar hospede
void cadastrarHospede() {
    Hospede *temp;
    int codigo;

    printf("Codigo do hospede: ");
    scanf("%d", &codigo);

    if (procurarHospede(codigo) != -1) {
        printf("Codigo ja cadastrado!\n");
        return;
    }

    temp = (Hospede*) realloc(h, (nh + 1) * sizeof(Hospede));

    if (temp == NULL) {
        printf("Erro de memoria!\n");
        return;
    }

    h = temp;
    h[nh].codigo = codigo;

    printf("Nome: ");
    scanf(" %49[^\n]", h[nh].nome);

    printf("Contato: ");
    scanf(" %19s", h[nh].contato);

    nh++;

    printf("Hospede cadastrado!\n");
}


void listarHospedes() {
    int i;

    if (nh == 0) {
        printf("Nenhum hospede cadastrado!\n");
        return;
    }

    for (i = 0; i < nh; i++) {
        printf("\nCodigo: %d", h[i].codigo);
        printf("\nNome: %s", h[i].nome);
        printf("\nContato: %s\n", h[i].contato);
    }
}

void reservar() {
    int codigo, numero, dias, pos, i;
    Reserva *temp;

    printf("Codigo do hospede: ");
    scanf("%d", &codigo);

    if (procurarHospede(codigo) == -1) {
        printf("Hospede nao cadastrado!\n");
        return;
    }

    printf("Numero do quarto: ");
    scanf("%d", &numero);

    pos = procurarQuarto(numero);

    if (pos == -1 || q[pos].ocupado) {
        printf("Quarto indisponivel!\n");
        return;
    }

    for (i = 0; i < nr; i++) {
        if (r[i].quarto == numero && r[i].status != 2) {
            printf("Quarto ja possui reserva!\n");
            return;
        }
    }

    printf("Quantidade de diarias: ");
    scanf("%d", &dias);

    if (dias <= 0) {
        printf("Quantidade invalida!\n");
        return;
    }

    temp = (Reserva*) realloc(r, (nr + 1) * sizeof(Reserva));

    if (temp == NULL) {
        printf("Erro de memoria!\n");
        return;
    }

    r = temp;

    r[nr].codigo = codigoReserva++;
    r[nr].hospede = codigo;
    r[nr].quarto = numero;
    r[nr].diarias = dias;
    r[nr].valor = q[pos].diaria * dias;
    r[nr].status = 0;

    printf("Reserva realizada!\n");
    printf("Codigo: %d\n", r[nr].codigo);
    printf("Valor: R$ %.2f\n", r[nr].valor);

    nr++;
}

// Check-in
void checkIn() {
    int codigo, i, pos;

    printf("Codigo da reserva: ");
    scanf("%d", &codigo);

    for (i = 0; i < nr; i++) {
        if (r[i].codigo == codigo && r[i].status == 0) {
            pos = procurarQuarto(r[i].quarto);

            if (pos == -1 || q[pos].ocupado) {
                printf("Quarto indisponivel!\n");
                return;
            }

            q[pos].ocupado = 1;
            r[i].status = 1;

            printf("Check-in realizado!\n");
            return;
        }
    }

    printf("Reserva nao encontrada!\n");
}

// Check-out
void checkOut() {
    int codigo, i, pos;

    printf("Codigo da reserva: ");
    scanf("%d", &codigo);

    for (i = 0; i < nr; i++) {
        if (r[i].codigo == codigo && r[i].status == 1) {
            pos = procurarQuarto(r[i].quarto);

            if (pos != -1)
                q[pos].ocupado = 0;

            r[i].status = 2;

            printf("Check-out realizado!\n");
            printf("Valor: R$ %.2f\n", r[i].valor);
            return;
        }
    }

    printf("Reserva nao encontrada!\n");
}

// Relatorio
void relatorio() {
    int i, ocupados = 0, finalizadas = 0;
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    







 
    float total = 0;

    for (i = 0; i < nq; i++) {
        if (q[i].ocupado)
            ocupados++;
    }

    for (i = 0; i < nr; i++) {
        if (r[i].status == 2) {
            total += r[i].valor;
            finalizadas++;
        }
    }

    printf("\n===== RELATORIO =====\n");
    printf("Total de quartos: %d\n", nq);
    printf("Quartos ocupados: %d\n", ocupados);
    printf("Quartos disponiveis: %d\n", nq - ocupados);
    printf("Hospedagens finalizadas: %d\n", finalizadas);
    printf("Faturamento: R$ %.2f\n", total);
}

// Programa principal
int main() {
    int op;

    do {
        printf("\n===== SISTEMA DE HOTEL =====\n");
        printf("1 - Cadastrar quarto\n");
        printf("2 - Listar quartos\n");
        printf("3 - Pesquisar quarto\n");
        printf("4 - Editar quarto\n");
        printf("5 - Excluir quarto\n");
        printf("6 - Cadastrar hospede\n");
        printf("7 - Listar hospedes\n");
        printf("8 - Fazer reserva\n");
        printf("9 - Check-in\n");
        printf("10 - Check-out\n");
        printf("11 - Relatorio\n");
        printf("0 - Sair\n");

        printf("\nEscolha: ");
        scanf("%d", &op);

        switch (op) {
            case 1: cadastrarQuarto(); break;
            case 2: listarQuartos(); break;
            case 3: pesquisarQuarto(); break;
            case 4: editarQuarto(); break;
            case 5: excluirQuarto(); break;
            case 6: cadastrarHospede(); break;
            case 7: listarHospedes(); break;
            case 8: reservar(); break;
            case 9: checkIn(); break;
            case 10: checkOut(); break;
            case 11: relatorio(); break;
            case 0: printf("Sistema encerrado!\n"); break;
            default: printf("Opcao invalida!\n");
        }

    } while (op != 0);

    free(q);
    free(h);
    free(r);

    return 0;
}