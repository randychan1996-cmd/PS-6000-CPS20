#ifndef ONLINE_ADDITIOANAPP_H

#define ONLINE_ADDITIOANAPP_H



#include <QMutex>

#include <QTimer>

 

#include <oms/data_all.h> 

#include <oms/oms_database.h>

#include <oms/qt_application.h>



#include "main.h"

#include "CSimulator.h"



class COmsApp;

extern COmsApp* g_SApp;



class COmsApp	:public QtApplication

{

	Q_OBJECT

public: 

	COmsApp(int& argc ,char** argv, SignalHandler sigtermHandler ,OptionList optionList,

		EnvironmentScope environmentScope,

		Boolean constructDatabase = true,

			   Boolean mtSafeOMSDatabase = false,

			   int notificationBufferSize = 0,

			   SqlOptionsRequirement sqlOptionsRequirement =

			   SQL_OPTIONS_MANDATORY,

			   OMString usageNote = "",

			   Boolean ignoreInvalidCommandLineArgs = false);		

	virtual ~COmsApp();	



public: //实时库实用封装函数

	void WriteIntToOMS(ObId ObjID,const char * ATypeName,int status,bool IsSOE=FALSE,timespec_t* writeTime = NULL );

	void WriteObIdToOMS(ObId ObjID,const char *  ATypeName,ObId status,bool IsSOE=FALSE,timespec_t* writeTime = NULL );

	void WriteFloatToOMS(ObId ObjID,const char * ATypeName,float value,bool IsSOE=FALSE,timespec_t* writeTime = NULL );

	void WriteStringToOMS(ObId ObjID,const char * ATypeName,OMString value);

	void ReadIntFromOMS(ObId ObjID,const char * ATypeName,int* pvalue);

	void ReadObIdFromOMS(ObId ObjID,const char * ATypeName,ObId* pvalue);

	void ReadStringFromOMS(ObId ObjID,const char * ATypeName,OMString& str);

	void ReadFloatFromOMS(ObId ObjID,const char * ATypeName,float& value);

	void ReadTimeFromOMS(ObId ObjID,const char * ATypeName,TimeData& pvalue );

	int  WriteTimeToOMS(ObId ObjID,const char * ATypeName,const TimeData& pvalue );

	void ReadContainerFromOMS(ObId ObjID,const char * ATypeName,ContainerData& value );

	void WriteIntToOMSIfNotEqual(ObId ObjID,const char * ATypeName,int value);

	void WriteObIdToOMSIfNotEqual(ObId ObjID,const char * ATypeName,ObId value);

	bool WriteFileToOMS(ObId objID, const char* ATypeName, OMString strFile);



	//	寻找同一个父节点ParentObId 下的类型是OTypeName 的对象的个数

	//  parentObId == 0 时 表示 忽略父节点这个条件

	ObId*	FindObjects(const char * OTypeName,ObId ParentObId ,int& NumberOfObjects);	 

	void	deleteObject( ObId* pId, int cnt );//use with FindObject in pair



	void	ExceptionCallback(CALLBACKREASON reason);

	void	reloadData();



private:

	QMutex *_mutex_WriteInttoOMS;

	QMutex *_mutex_WriteObIdtoOMS;

	QMutex *_mutex_WriteFloattoOMS;

	QMutex *_mutex_WriteStringtoOMS;

	QMutex *_mutex_ReadIntfromOMS;

	QMutex *_mutex_ReadObIdfromOMS;

	QMutex *_mutex_ReadStringfromOMS;

	QMutex *_mutex_ReadFloatfromOMS;



	QMutex *_mutex_ReadTimeDatafromOMS;

	QMutex *_mutex_WriteTimeToOMS;

	QMutex *_mutex_ReadContainerFromOMS;



public:

	Database*	_oms;



	QTimer*				_timer;

	CSimulator*	_substituteState;

	int		_cntSubstituteState;

	bool	_bUseCallback;

public slots:

	void	onTimeout();

	void	onWriteOMS();

};



#endif 

