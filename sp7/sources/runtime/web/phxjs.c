#define PHXJS_BUILD
#include "../../sdk/phxjs.h"
#include "phxjs_eval.h"
BOOL WINAPI PhoenixJsEval(const char *source,DWORD length,char *out,DWORD capacity){
 enum phxjs_result result=phxjs_eval(source,length,out,capacity);
 switch(result){
 case PHXJS_SUCCESS: return TRUE;
 case PHXJS_BAD_ARGUMENT: SetLastError(ERROR_INVALID_PARAMETER); break;
 case PHXJS_OUTPUT_TOO_SHORT: SetLastError(ERROR_INSUFFICIENT_BUFFER); break;
 case PHXJS_MEMORY_LIMIT: SetLastError(ERROR_NOT_ENOUGH_MEMORY); break;
 case PHXJS_EXEC_LIMIT: SetLastError(ERROR_TIMEOUT); break;
 default: SetLastError(ERROR_INVALID_DATA); break;
 }
 return FALSE;
}
