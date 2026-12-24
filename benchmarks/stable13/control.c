#include "../../src/runtime.h"
#include "../../src/text.h"
#include "../../src/words.h"
int main(int argc,char **argv) {
    if(argc!=2) return 2;
    char *s=bf_text_read(argv[1],0);
    printf("%d\n",bf_text_words(s,0));
    release(s);
}
