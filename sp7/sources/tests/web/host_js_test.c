#include "../../runtime/web/phxjs_eval.h"
#include <stdio.h>
#include <string.h>
static unsigned count, failed;
static void check(const char *name, const char *src, enum phxjs_result want, const char *value, size_t cap) {
 char out[256];
 enum phxjs_result got=phxjs_eval(src,strlen(src),out,cap);
 ++count;
 if(got!=want || (want==PHXJS_SUCCESS && strcmp(out,value))) {
  ++failed; fprintf(stderr,"%s FAIL: got %d expected %d\n",name,got,want);
 } else printf("%s PASS\n",name);
}
int main(void) {
 check("arithmetic","6*7",PHXJS_SUCCESS,"42",256);
 check("closure","(function(x){return function(y){return x+y;};})(20)(22)",PHXJS_SUCCESS,"42",256);
 check("array","[1,2,3].map(function(x){return x*x;})",PHXJS_SUCCESS,"[1,4,9]",256);
 check("undefined","void 0",PHXJS_SUCCESS,"null",256);
 check("regex","/^phoenix$/i.test('Phoenix')",PHXJS_SUCCESS,"true",256);
 check("typed array","new Uint8Array([1,2,3])[2]",PHXJS_SUCCESS,"3",256);
 check("no OS bridge","typeof document+','+typeof require",PHXJS_SUCCESS,"\"undefined,undefined\"",256);
 check("throw","throw new Error('test')",PHXJS_SCRIPT_ERROR,"",256);
 check("small output","'abcdef'",PHXJS_OUTPUT_TOO_SHORT,"",4);
 check("infinite loop","while(true){}",PHXJS_EXEC_LIMIT,"",256);
 check("loop in try","try { while(true){} } catch(e) { 42; }",PHXJS_EXEC_LIMIT,"",256);
 check("large allocation","new Uint8Array(33554432)",PHXJS_MEMORY_LIMIT,"",256);
 check("fresh context","6*7",PHXJS_SUCCESS,"42",256);
 printf("PHXJS_HOST_TESTS %u/%u\n",count-failed,count);
 return failed?1:0;
}
