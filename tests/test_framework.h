#ifndef TEST_FRAMEWORK_H
#define TEST_FRAMEWORK_H

#include <stdio.h>

static int tf_checks;
static int tf_failures;

#define CHECK(cond)                                                              \
    do {                                                                         \
        tf_checks++;                                                             \
        if (!(cond)) {                                                           \
            tf_failures++;                                                       \
            printf("  FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);             \
        }                                                                        \
    } while (0)

#define CHECK_EQ(expected, actual)                                               \
    do {                                                                         \
        unsigned long tf_e = (unsigned long)(expected);                          \
        unsigned long tf_a = (unsigned long)(actual);                            \
        tf_checks++;                                                             \
        if (tf_e != tf_a) {                                                      \
            tf_failures++;                                                       \
            printf("  FAIL %s:%d: %s == %s (expected 0x%lX, got 0x%lX)\n",       \
                   __FILE__, __LINE__, #actual, #expected, tf_e, tf_a);          \
        }                                                                        \
    } while (0)

#define RUN_TEST(fn)                                                             \
    do {                                                                         \
        int tf_before = tf_failures;                                             \
        fn();                                                                    \
        printf("[%s] %s\n", tf_failures == tf_before ? " OK " : "FAIL", #fn);    \
    } while (0)

#define TEST_SUMMARY()                                                           \
    (printf("%d checks, %d failed\n", tf_checks, tf_failures),                   \
     tf_failures == 0 ? 0 : 1)

#endif
