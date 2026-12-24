#include "../../sdk/phxjs.h"
#include <stdio.h>
#include <string.h>
static int test(const char *name,const char *src,const char *want){
 char result[256];
 int ok=PhoenixJsEval(src,(DWORD)strlen(src),result,sizeof(result))&&!strcmp(result,want);
 printf("%s: %s\n",name,ok?"PASS":"FAIL");return ok;
}
int main(void){
 char out[4];int ok=1;
 ok&=test("Arithmetic","6*7","42");
 ok&=test("Functions and closures","(function(x){return function(y){return x+y;};})(20)(22)","42");
 ok&=test("Arrays and map","[1,2,3].map(function(x){return x*x;})","[1,4,9]");
 ok&=test("JSON","JSON.parse('{\"a\":42}').a","42");
 ok&=test("Regular expressions","/^phoenix$/i.test('Phoenix')","true");
 ok&=test("Typed arrays","new Uint8Array([1,2,3])[2]","3");
 ok&=test("No browser or OS bridge","typeof document+','+typeof require","\"undefined,undefined\"");
 ok&=!PhoenixJsEval("throw new Error('test')",23,out,sizeof(out));
 ok&=!PhoenixJsEval("'abcdef'",8,out,sizeof(out))&&GetLastError()==ERROR_INSUFFICIENT_BUFFER;
 ok&=!PhoenixJsEval("while(true){}",(DWORD)strlen("while(true){}"),out,sizeof(out))&&GetLastError()==ERROR_TIMEOUT;
 ok&=!PhoenixJsEval("new Uint8Array(33554432)",(DWORD)strlen("new Uint8Array(33554432)"),out,sizeof(out))&&GetLastError()==ERROR_NOT_ENOUGH_MEMORY;
 ok&=test("Fresh context after limits","6*7","42");
 puts(ok?"PHXJS PASS":"PHXJS FAIL");return ok?0:1;
}
