#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define V int

typedef struct {
    V*  vet;
    int c;
    int n;
} pilha;

pilha criar_pilha(void) {
    pilha p;
    p.c   = 5;
    p.n   = 0;
    p.vet = (V*) malloc(p.c * sizeof(V));
    return p;
}

void liberar_pilha(pilha* p) {
    free(p->vet);
    p->vet = NULL;
    p->c   = 0;
    p->n   = 0;
}

void push(pilha* p, V v) {
    if (p->n == p->c) {
        p->c  *= 2;
        p->vet = (V*) realloc(p->vet, p->c * sizeof(V));
    }
    p->vet[p->n] = v;
    p->n++;
}

V obter_topo(pilha* p) {
    if (p->n == 0) {
        fprintf(stderr, "Erro: pilha vazia.\n");
        return (V){0};
    }
    return p->vet[p->n - 1];
}

V pop(pilha* p) {
    if (p->n == 0) {
        fprintf(stderr, "Erro: pilha vazia.\n");
        return (V){0};
    }
    p->n--;
    return p->vet[p->n];
}

int tamanho_pilha(pilha* p) {
    return p->n;
}

int pilha_vazia(pilha* p) {
    return p->n == 0 ? 1 : 0;
}

void limpar_pilha(pilha* p) {
    p->n = 0;
}

void imprimir(pilha* p) {
    pilha aux = criar_pilha();

    while (!pilha_vazia(p)) {
        V elem = pop(p);
        printf("%d\n", elem);
        push(&aux, elem);
    }

    while (!pilha_vazia(&aux))
        push(p, pop(&aux));

    liberar_pilha(&aux);
}

int pilhas_iguais(pilha* a, pilha* b) {
    if (tamanho_pilha(a) != tamanho_pilha(b))
        return 0;

    pilha aux_a = criar_pilha();
    pilha aux_b = criar_pilha();
    int igual = 1;

    while (!pilha_vazia(a)) {
        V va = pop(a);
        V vb = pop(b);
        push(&aux_a, va);
        push(&aux_b, vb);
        if (va != vb)
            igual = 0;
    }

    while (!pilha_vazia(&aux_a)) {
        push(a, pop(&aux_a));
        push(b, pop(&aux_b));
    }

    liberar_pilha(&aux_a);
    liberar_pilha(&aux_b);
    return igual;
}

void decimal_para_binario(int x, char* sb) {
    if (x == 0) {
        sb[0] = '0';
        sb[1] = '\0';
        return;
    }

    pilha p = criar_pilha();

    while (x > 0) {
        push(&p, x % 2);
        x /= 2;
    }

    int i = 0;
    while (!pilha_vazia(&p))
        sb[i++] = '0' + pop(&p);
    sb[i] = '\0';

    liberar_pilha(&p);
}

int verificar_parenteses(char* expressao) {
    pilha p = criar_pilha();

    for (int i = 0; expressao[i] != '\0'; i++) {
        char c = expressao[i];
        if (c == '(') {
            push(&p, (V)'(');
        } else if (c == ')') {
            if (pilha_vazia(&p)) {
                liberar_pilha(&p);
                return 0;
            }
            pop(&p);
        }
    }

    int resultado = pilha_vazia(&p) ? 1 : 0;
    liberar_pilha(&p);
    return resultado;
}

int verificar_delimitadores(char* expressao) {
    pilha p = criar_pilha();

    for (int i = 0; expressao[i] != '\0'; i++) {
        char c = expressao[i];

        if (c == '(' || c == '[' || c == '{') {
            push(&p, (V)c);
        } else if (c == ')' || c == ']' || c == '}') {
            if (pilha_vazia(&p)) {
                liberar_pilha(&p);
                return 0;
            }
            V topo = pop(&p);
            if ((c == ')' && topo != '(') ||
                (c == ']' && topo != '[') ||
                (c == '}' && topo != '{')) {
                liberar_pilha(&p);
                return 0;
            }
        }
    }

    int resultado = pilha_vazia(&p) ? 1 : 0;
    liberar_pilha(&p);
    return resultado;
}

void inverter(pilha* p) {
    pilha aux1 = criar_pilha();
    pilha aux2 = criar_pilha();

    while (!pilha_vazia(p))     push(&aux1, pop(p));
    while (!pilha_vazia(&aux1)) push(&aux2, pop(&aux1));
    while (!pilha_vazia(&aux2)) push(p,     pop(&aux2));

    liberar_pilha(&aux1);
    liberar_pilha(&aux2);
}

pilha clonar_pilha(pilha* p) {
    pilha aux   = criar_pilha();
    pilha clone = criar_pilha();

    while (!pilha_vazia(p))
        push(&aux, pop(p));

    while (!pilha_vazia(&aux)) {
        V elem = pop(&aux);
        push(p, elem);
        push(&clone, elem);
    }

    liberar_pilha(&aux);
    return clone;
}

static int precedencia(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '^')              return 3;
    return 0;
}

static int assoc_direita(char op) {
    return op == '^';
}

int infixa_para_posfixa(char* expr_infixa, char* expr_posfixa) {
    pilha ops = criar_pilha();
    int j = 0;

    for (int i = 0; expr_infixa[i] != '\0'; i++) {
        char c = expr_infixa[i];

        if (c == ' ') continue;

        if (c >= '0' && c <= '9') {
            expr_posfixa[j++] = c;
            expr_posfixa[j++] = ' ';

        } else if (c == '(') {
            push(&ops, (V)c);

        } else if (c == ')') {
            int achou = 0;
            while (!pilha_vazia(&ops)) {
                V topo = pop(&ops);
                if (topo == '(') { achou = 1; break; }
                expr_posfixa[j++] = (char)topo;
                expr_posfixa[j++] = ' ';
            }
            if (!achou) {
                liberar_pilha(&ops);
                expr_posfixa[0] = '\0';
                return 0;
            }

        } else if (c == '+' || c == '-' || c == '*' || c == '/' || c == '^') {
            while (!pilha_vazia(&ops)) {
                V topo = obter_topo(&ops);
                if (topo == '(') break;
                if (assoc_direita(c)) {
                    if (precedencia(topo) > precedencia(c)) {
                        expr_posfixa[j++] = (char)pop(&ops);
                        expr_posfixa[j++] = ' ';
                    } else break;
                } else {
                    if (precedencia(topo) >= precedencia(c)) {
                        expr_posfixa[j++] = (char)pop(&ops);
                        expr_posfixa[j++] = ' ';
                    } else break;
                }
            }
            push(&ops, (V)c);

        } else {
            liberar_pilha(&ops);
            expr_posfixa[0] = '\0';
            return 0;
        }
    }

    while (!pilha_vazia(&ops)) {
        V topo = pop(&ops);
        if (topo == '(') {
            liberar_pilha(&ops);
            expr_posfixa[0] = '\0';
            return 0;
        }
        expr_posfixa[j++] = (char)topo;
        expr_posfixa[j++] = ' ';
    }

    if (j > 0 && expr_posfixa[j-1] == ' ') j--;
    expr_posfixa[j] = '\0';

    liberar_pilha(&ops);
    return 1;
}

int main(void) {
    printf("=== Q1: push / pop / topo ===\n");
    pilha p = criar_pilha();
    push(&p, 10); push(&p, 20); push(&p, 30);
    printf("topo: %d\n", obter_topo(&p));
    printf("pop:  %d\n", pop(&p));
    printf("tam:  %d\n", tamanho_pilha(&p));
    limpar_pilha(&p);
    printf("vazia: %d\n", pilha_vazia(&p));

    printf("\n=== Q2a: imprimir ===\n");
    push(&p, 1); push(&p, 2); push(&p, 3);
    imprimir(&p);
    printf("tam apos imprimir: %d\n", tamanho_pilha(&p));

    printf("\n=== Q2b: pilhas_iguais ===\n");
    pilha q = criar_pilha();
    push(&q, 1); push(&q, 2); push(&q, 3);
    printf("iguais (1): %d\n", pilhas_iguais(&p, &q));
    push(&q, 99);
    printf("iguais (0): %d\n", pilhas_iguais(&p, &q));
    pop(&q);

    printf("\n=== Q2c: decimal_para_binario ===\n");
    char sb[64];
    decimal_para_binario(754, sb); printf("754 -> %s\n", sb);
    decimal_para_binario(0,   sb); printf("0   -> %s\n", sb);
    decimal_para_binario(1,   sb); printf("1   -> %s\n", sb);

    printf("\n=== Q2d: verificar_parenteses ===\n");
    printf("(3+4)           -> %d\n", verificar_parenteses("(3+4)"));
    printf("1+2*((3+4)/5)) -> %d\n", verificar_parenteses("1+2*((3+4)/5))"));
    printf("1+2*)(3+4)      -> %d\n", verificar_parenteses("1+2*)(3+4)"));

    printf("\n=== Q2e: verificar_delimitadores ===\n");
    printf("{(3+4)*[5+6]}       -> %d\n", verificar_delimitadores("{(3+4)*[5+6]}"));
    printf("{(3+4})             -> %d\n", verificar_delimitadores("{(3+4})"));
    printf("([{[({3+4})]}])*[] -> %d\n", verificar_delimitadores("([{[({3+4})]}])*[]"));

    printf("\n=== Q2f: inverter ===\n");
    liberar_pilha(&p);
    p = criar_pilha();
    push(&p, 1); push(&p, 2); push(&p, 3);
    inverter(&p);
    printf("topo (deve ser 1): %d\n", obter_topo(&p));

    printf("\n=== Q2g: clonar_pilha ===\n");
    limpar_pilha(&p);
    push(&p, 10); push(&p, 20); push(&p, 30);
    pilha c = clonar_pilha(&p);
    printf("clone igual original: %d\n", pilhas_iguais(&p, &c));
    liberar_pilha(&c);

    printf("\n=== Q2h: infixa_para_posfixa ===\n");
    char posfixa[256];
    infixa_para_posfixa("3+4",     posfixa); printf("3+4     -> %s\n", posfixa);
    infixa_para_posfixa("3+4*2",   posfixa); printf("3+4*2   -> %s\n", posfixa);
    infixa_para_posfixa("(3+4)*2", posfixa); printf("(3+4)*2 -> %s\n", posfixa);
    infixa_para_posfixa("2^3^2",   posfixa); printf("2^3^2   -> %s\n", posfixa);
    printf("(1+2 invalido -> %d\n", infixa_para_posfixa("(1+2", posfixa));

    liberar_pilha(&p);
    liberar_pilha(&q);
    return 0;
}