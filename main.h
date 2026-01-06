#ifndef  MAIN_H_INCLUDE 

#define  MAIN_H_INCLUDE 



#include <QString>

class COmsApp;

extern COmsApp* g_SApp;



#if defined (CPS_ONLINEADDITION_VERSION_STR)

#undef CPS_ONLINEADDITION_VERSION_STR

#endif

#define CPS_ONLINEADDITION_VERSION_STR "0.2.1"



extern const char *CPS_ONLINEADDITION_REMARK_STR ;





#define CHARBUFSIZE 255

#define TIMEOUT_INTERVAL 1000

#define SUBSTITUTE_INTERVAL  90//refresh ied substitute state per 90 seconds 





//以下为程序日志文件的目录和文件名的宏定义

#define DEBUG_FILE      "dmsimulator.txt" 



void PrintError();

void safe_sleep(int seconds) ;

void safe_usleep(int useconds) ; 

OMString IntToString(long num) ;

QString FloatToQString(float num);

OMString ObIdToString(ObId num);  

QString ObIdToQString(ObId num);



void	TraceToFile1( const QString content,const QString filename = DEBUG_FILE  );

bool	initOType_AType();

#endif

