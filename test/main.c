// Runs all tests. With a file name, the results also go there as JUnit XML.
#include "tests.h"

int check_failed;

static const struct {
    const char *file;
    const char *name;
    void (*run)(void);
} tests[] = {
#define ENTRY(file, name) {"test/test_" #file ".c", #name, name},
    TESTS(ENTRY)
};

int main(int argc, char **argv)
{
    int count = sizeof tests / sizeof *tests;
    int failures = 0;
    FILE *xml = argc > 1 ? fopen(argv[1], "w") : NULL;
    if (argc > 1 && !xml) {
        perror(argv[1]);
        return 2;
    }
    if (xml) {
        fprintf(xml, "<testsuite name=\"robot\" tests=\"%d\">\n", count);
    }
    for (int i = 0; i < count; i++) {
        check_failed = 0;
        tests[i].run();
        failures += check_failed;
        printf("%s %s\n", check_failed ? "FAILED" : "ok    ", tests[i].name);
        if (xml) {
            fprintf(xml, "  <testcase name=\"%s\" file=\"%s\">%s</testcase>\n", tests[i].name,
                    tests[i].file, check_failed ? "<failure/>" : "");
        }
    }
    printf("\n%d of %d tests passed\n", count - failures, count);
    if (xml && (fprintf(xml, "</testsuite>\n") < 0 || fclose(xml) != 0)) {
        perror(argv[1]);
        return 2;
    }
    return failures ? 1 : 0;
}
