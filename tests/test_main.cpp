#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#define DOCTEST_CONFIG_NO_MULTITHREADING

#if defined(__MINGW32__) || defined(__MINGW64__)
    #include<time.h>
    inline int gmtime_s(struct tm* tmDest, const time_t* sourceTime){
        struct tm* res = gmtime(sourceTime);
        if(res){
            *tmDest = *res;
            return 0;
        }
        return -1;
    }
#endif //esse if garante que essa função só vai ser compilada se a pessoa estiver usando o MINGW, é para consertar o erro de compilação da versão anterior.

#include "doctest.h"

//este ficheiro fica vazio, é apenas para inicializar o framework.