#include <stdio.h>
#include "mpc.h"

static char input[2048];

long eval_op(long x, char* op, long y) {
    if (strcmp(op, "+") == 0) { return x + y; }
    if (strcmp(op, "-") == 0) { return x - y; }
    if (strcmp(op, "*") == 0) { return x * y; }
    if (strcmp(op, "/") == 0) { return x / y; }
}

long eval(mpc_ast_t* t) {
    if (strstr(t->tag, "number")) {
        return atoi(t->contents);
    }

    char* op = t->children[1]->contents;

    long x = eval(t->children[2]);

    int i = 3;
    while (strstr(t->children[i]->tag, "expr")) {
        x = eval_op(x, op, eval(t->children[i]));
        i++;
    }

    return x;
}

int main(int argc, char** argv) {

    mpc_parser_t* Number = mpc_new("number");
    mpc_parser_t* Operator = mpc_new("operator");
    mpc_parser_t* Expr = mpc_new("expr");
    mpc_parser_t* Lispy = mpc_new("lispy");

    mpca_lang(MPCA_LANG_DEFAULT,
    "                                                         \
        number   : /-?[0-9]+/ ;                               \
        operator : '+' | '-' | '*' | '/' ;                    \
        expr     : <number> | '(' <operator> <expr>+ ')' ;    \
        lispy     : /^/ <operator> <expr>+ /$/   ;                     \
    ",      /* lispy: 后面的写法是很深刻的。/^/ /$/ 叫做正则零宽匹配。即，我们写这俩的目的是不允许合法的完整正则周围出现“赘余” */
            /* 实际上， /^/ 是可以省略的。因为 mpc_parse 默认从头开始匹配 */
            /* 但是  ，/$/ 是必要的。因为 mpc_parse 允许 partial match. 这样，我们就比必须用 /$/ 限制在合法正则后面没有任何赘余 */
    Number, Operator, Expr, Lispy
    );

    puts("Lispy Version 11.4.51.4");
    puts("Press Ctrl+c to Exit\n");

    while (1) {
        fputs("lispy>", stdout);

        fgets(input, 2048, stdin);

        mpc_result_t r;
        if (mpc_parse("<stdin>", input, Lispy, &r)) {
            long result = eval(r.output);
            printf("%li\n", result);
            mpc_ast_delete(r.output);
        } else {
            mpc_err_print(r.error);
            mpc_err_delete(r.error);
        }
    }

    mpc_cleanup(4, Number, Operator, Expr, Lispy);

    return 0;
}