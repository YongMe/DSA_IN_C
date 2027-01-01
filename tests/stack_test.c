#include "../include/stack.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* lets the sanitizer return NULL for a huge malloc instead of aborting */
const char *__asan_default_options(void) { return "allocator_may_return_null=1"; }

static Element make_int(int v)    { Element e = { .type = TYPE_INT, .value.i = v };    return e; }
static Element make_str(char *v)  { Element e = { .type = TYPE_STRING, .value.s = v }; return e; }

static void push_int(Stack *s, int v) { Element e = make_int(v); stack_push(s, &e); }

static void pop_expect_int(Stack *s, int v) {
    Element *e = stack_pop(s);
    assert(e != NULL && e->type == TYPE_INT && e->value.i == v);
    element_free(&e);
    assert(e == NULL);
}

static void pop_expect_str(Stack *s, const char *v) {
    Element *e = stack_pop(s);
    assert(e != NULL && e->type == TYPE_STRING && strcmp(e->value.s, v) == 0);
    element_free(&e);
}

static void test_init(void) {
    assert(stack_init(0) == NULL);
    assert(stack_init(-1) == NULL);
    assert(stack_init(INT_MIN) == NULL);

    Stack *s = stack_init(3);
    assert(s && stack_isEmpty(s) && !stack_isFull(s) && stack_size(s) == 0);
    stack_free(&s);
    assert(s == NULL);

    /* enormous: must either fail cleanly or work */
    s = stack_init(INT_MAX);
    stack_free(&s);
}

static void test_null_arguments(void) {
    Element e = make_int(1);
    Element *none = NULL;
    stack_push(NULL, &e);
    assert(stack_pop(NULL) == NULL);
    assert(stack_peek(NULL) == NULL);
    assert(stack_size(NULL) == 0);
    assert(stack_isEmpty(NULL) && stack_isFull(NULL));
    stack_display(NULL);
    stack_clear(NULL);
    stack_free(NULL);
    element_display(NULL);
    element_free(NULL);
    element_free(&none);

    Stack *s = stack_init(1);
    stack_push(s, NULL);
    assert(stack_isEmpty(s));
    stack_free(&s);
    stack_free(&s);   /* second free must be harmless */
}

static void test_capacity_one(void) {
    Stack *s = stack_init(1);
    for (int i = 0; i < 1000; i++) {
        push_int(s, i);
        assert(stack_isFull(s));
        push_int(s, -1);              /* overflow */
        assert(stack_size(s) == 1);
        pop_expect_int(s, i);
        assert(stack_pop(s) == NULL); /* underflow */
        assert(stack_peek(s) == NULL);
        assert(stack_size(s) == 0);
    }
    stack_free(&s);
}

static void test_all_types(void) {
    Stack *s = stack_init(5);
    Element in[5] = {
        make_int(INT_MIN),
        { .type = TYPE_FLOAT, .value.f = -0.5f },
        make_str("hello world"),
        { .type = TYPE_BOOLEAN, .value.b = 0 },
        { .type = TYPE_CHAR, .value.c = '\0' },
    };
    for (int i = 0; i < 5; i++) stack_push(s, &in[i]);
    stack_display(s);

    for (int i = 4; i >= 0; i--) {
        Element *e = stack_pop(s);
        assert(e && e->type == in[i].type);
        switch (e->type) {
            case TYPE_INT:     assert(e->value.i == INT_MIN); break;
            case TYPE_FLOAT:   assert(e->value.f == -0.5f); break;
            case TYPE_STRING:  assert(strcmp(e->value.s, "hello world") == 0); break;
            case TYPE_BOOLEAN: assert(e->value.b == 0); break;
            case TYPE_CHAR:    assert(e->value.c == '\0'); break;
        }
        element_free(&e);
    }
    assert(stack_isEmpty(s));
    stack_free(&s);
}

static void test_strings(void) {
    Stack *s = stack_init(3);
    char buf[] = "original";
    Element e = make_str(buf);
    stack_push(s, &e);
    strcpy(buf, "changed!");
    assert(strcmp(stack_peek(s)->value.s, "original") == 0);

    /* push the stack's own top element again */
    stack_push(s, stack_peek(s));
    assert(stack_size(s) == 2);
    assert(stack_peek(s)->value.s != NULL);
    pop_expect_str(s, "original");
    pop_expect_str(s, "original");

    static char big[100000];
    memset(big, 'x', sizeof(big) - 1);
    e = make_str(big);
    stack_push(s, &e);
    pop_expect_str(s, big);

    e = make_str("");
    stack_push(s, &e);
    pop_expect_str(s, "");

    e = make_str(NULL);
    stack_push(s, &e);
    assert(stack_isEmpty(s));
    stack_free(&s);
}

static void test_rejected_pushes(void) {
    Stack *s = stack_init(1);
    Element bad = { .type = (DataTypes)99 };
    stack_push(s, &bad);
    assert(stack_isEmpty(s));

    push_int(s, 7);
    Element e = make_str("no room");   /* must not leak */
    stack_push(s, &e);
    pop_expect_int(s, 7);
    stack_free(&s);
}

static void test_clear_and_free_with_strings(void) {
    Stack *s = stack_init(100);
    stack_clear(s);                    /* clearing an empty stack */
    for (int round = 0; round < 50; round++) {
        for (int i = 0; i < 100; i++) {
            Element e = make_str("leak check");
            stack_push(s, &e);
        }
        stack_clear(s);
        assert(stack_isEmpty(s));
    }
    Element e = make_str("left inside");
    stack_push(s, &e);
    stack_free(&s);
}

/* random pushes and pops, compared against a plain array */
static void test_random(void) {
    enum { CAP = 16 };
    int model[CAP], n = 0;
    Stack *s = stack_init(CAP);
    srand(12345);
    for (int step = 0; step < 20000; step++) {
        if (rand() % 2) {
            if (n < CAP) { model[n++] = step; push_int(s, step); }
        } else if (n > 0) {
            pop_expect_int(s, model[--n]);
        }
        assert(stack_size(s) == n);
        assert(stack_isEmpty(s) == (n == 0));
        assert(stack_isFull(s) == (n == CAP));
        if (n > 0) assert(stack_peek(s)->value.i == model[n - 1]);
    }
    stack_free(&s);
}

#define RUN(t) do { fprintf(stderr, "RUN  %s\n", #t); t(); fprintf(stderr, "PASS %s\n", #t); } while (0)

int main(void) {
    RUN(test_init);
    RUN(test_null_arguments);
    RUN(test_capacity_one);
    RUN(test_all_types);
    RUN(test_strings);
    RUN(test_rejected_pushes);
    RUN(test_clear_and_free_with_strings);
    RUN(test_random);
    fprintf(stderr, "\nAll tests passed\n");
    return 0;
}
