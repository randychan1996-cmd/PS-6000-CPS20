

#include <iostream>

#include <QtGui>

#include "COmsApp.h"



COmsApp::COmsApp(int& argc ,char** argv, SignalHandler sigtermHandler ,OptionList optionList,EnvironmentScope environmentScope,

			   Boolean constructDatabase,

			   Boolean mtSafeOMSDatabase ,

			   int notificationBufferSize,

			   SqlOptionsRequirement sqlOptionsRequirement,

			   OMString usageNote,

			   Boolean ignoreInvalidCommandLineArgs)

:QtApplication (argc,argv,sigtermHandler, optionList,environmentScope,

				constructDatabase,

			   mtSafeOMSDatabase ,

			   notificationBufferSize,

			   sqlOptionsRequirement,

			   usageNote,

			   ignoreInvalidCommandLineArgs)

{

	_mutex_ReadObIdfromOMS = new QMutex() ;

	_mutex_WriteInttoOMS = new QMutex() ;

	_mutex_WriteObIdtoOMS = new QMutex() ;

	_mutex_WriteFloattoOMS = new QMutex() ;

	_mutex_WriteStringtoOMS = new QMutex() ;

	_mutex_ReadIntfromOMS = new QMutex() ;

	_mutex_ReadStringfromOMS = new QMutex() ;

	_mutex_ReadFloatfromOMS = new QMutex() ;



	_mutex_ReadTimeDatafromOMS = new QMutex() ;

	_mutex_WriteTimeToOMS = new QMutex() ;

	_mutex_ReadContainerFromOMS = new QMutex() ;



	// TODO: add construction code here

	_oms = getDatabase();



	_substituteState = NULL;

	_cntSubstituteState = 0;



	_timer = new QTimer();

	connect( _timer,SIGNAL(timeout()),this,SLOT(onTimeout()) );

	_timer->start( TIMEOUT_INTERVAL );



	_bUseCallback = false;

	Option* option = optionList.getOption("useCallback");

	if( option ){

		if( "yes"==((StringOption*)option)->getString() ){

			_bUseCallback = true;

		}

	}

//	IPCChannel* _ipc=getIpcChannel();



}



COmsApp::~COmsApp()

{}



void COmsApp::ExceptionCallback(CALLBACKREASON reason){

	switch(reason){

	case CBR_OMS_QUIT:

		break;



	case CBR_COMM_RECONNECTSUCESS:

		break;



	case CBR_COMM_EXCEPTION:

		break;

	case CBR_DB_UPDATED:

		std::cout << "OMSExecptionCallBack::CBR_DB_UPDATED"<<std::endl;

		this->reloadData();

		break;

	case CBR_DB_UPDATING:

		std::cout << "ExceptionCallback::CBR_DB_UPDATING"<<std::endl;

		break;

	default:

		break;

	}

}





void  COmsApp::onTimeout()//定时循环

{

	_cntSubstituteState++;

	if( _cntSubstituteState >= SUBSTITUTE_INTERVAL )

	{

		_cntSubstituteState = 0;

		//_substituteState->onRefreshIEDState();

	}

}



void COmsApp::onWriteOMS()

{

/**

	char* tp;

	if ( !(tp=getenv("CPS_ENV") ))

	{

		std::cout<<"getenv null"<<std::endl;

	}



	OMString strFile;

	strFile = strFile + "../accident/TEMPLATE_1356_20120627_143528_091.html";

	FileData data(strFile);

	IntegerData dataTrriger(1);

	

	ObId objID = 927712935937LL;

	try

	{

		AType anAType = _oms->matchAType( "AlarmReport" );

		AType atReportAlarmTrigger = _oms->matchAType( "ReportAlarmTrigger" );

		Request reqs[2];

		reqs[0].set( objID, anAType, (Data*)&data );

		reqs[1].set( objID, atReportAlarmTrigger,(Data*)&dataTrriger );

		{

			_oms->write( reqs,2 );

		}

	}

	catch(...)

	{

		std::cout<<"111111111111111111 write exception"<<std::endl;

		return;



	}

	/**/

}



void COmsApp::reloadData()

{

	/**

	int irandom = abs( rand() );

	int waittime = irandom%60;

	std::cout<<"===============waittime is "<<waittime<<std::endl;

	ACE_OS::sleep( waittime );

	/**/

}



//写整数到oms实时库

void COmsApp::WriteIntToOMS(ObId ObjID,const char *  ATypeName,int status,bool IsSOE,timespec_t* writeTime )

{	

	if( !ObjID ) {   return;    }

	_mutex_WriteInttoOMS->lock();

	try{ 

		//	cout<<"OBJID: "<<ObjID<<" Write int to OMS attr: "<<ATypeName <<" value: "<<status<<endl;

		IntegerData data(status); 

		AType	anAType=_oms->matchAType(ATypeName);



		Request req;

		if (IsSOE)

		{//WG_NORMAL_WRITE

			req.set( ObjID ,anAType ,  (Data*)&data ,NULL,0,NEQ_TIME_CHECK,writeTime);

			req.setWriteTime(writeTime);

			// 		cout<<"^^^^^^^^^^^" <<writeTime->tv_sec<<endl;

		//_oms->write(&req,1);  

		}

		else {

			req.set( ObjID ,anAType ,  (Data*)&data);     

		}

		//_oms->write(&req,1);  

		((Database*)_oms)->write(ObjID ,anAType ,  (Data*)&data);  

	}

	catch( Exception &e )

	{

		char szTemp[40]; 		sprintf(szTemp,"%lld",ObjID);

		char valuestr[40]; 		sprintf(valuestr,"%d",status);

		TraceToFile1( QString(" WriteIntToOMS error!\n objID: ")+szTemp +QString(" attr: ")+ATypeName+

			QString(" value: ")+ valuestr);

		std::cout<<"###Error: In WriteIntToOMS(),ObjID="<<ObjID<<e.getDescription()<<std::endl;			

	}



	_mutex_WriteInttoOMS->unlock();

}





void COmsApp::WriteIntToOMSIfNotEqual (ObId ObjID,const char *  ATypeName,int value)

{

	if( !ObjID ) { return;  }

	try{

		int tmp_int; 

		ReadIntFromOMS (ObjID,ATypeName,&tmp_int );

		if ( tmp_int != value )

			WriteIntToOMS (ObjID ,ATypeName , value );

	}

	catch(Exception &e)

	{

		std::cout<<"###Error: In WriteIntToOMSIfNotEqual"<<ObjID<<e.getDescription()<<std::endl;

	}

}



void COmsApp::WriteObIdToOMS(ObId ObjID,const char *  ATypeName,ObId status,bool IsSOE,timespec_t* writeTime )

{

	if( !ObjID ){  return;  }

	_mutex_WriteObIdtoOMS->lock();

	//	cout<<"OBJID: "<<ObjID<<" Write int to OMS attr: "<<ATypeName <<" value: "<<status<<endl;

	try{ 		

		LinkData data(status); 

		AType	anAType=_oms->matchAType(ATypeName);



		Request req;

		if (IsSOE)

		{//WG_NORMAL_WRITE

			req.set( ObjID ,anAType ,  (Data*)&data ,NULL,0,NEQ_TIME_CHECK,writeTime);

			req.setWriteTime(writeTime);

			// 		cout<<"^^^^^^^^^^^" <<writeTime->tv_sec<<endl;

		}

		else 

		{	req.set( ObjID ,anAType ,  (Data*)&data);    } 



		_oms->write(&req,1);  

	}

	catch(Exception &e)

	{

		char szTemp[40]; 		sprintf(szTemp,"%lld",ObjID);

		char valuestr[40]; 		sprintf(valuestr,"%lld",status);

		TraceToFile1( QString(" WriteObIdToOMS error! objID: ")+ szTemp +QString(" attr: ")+ATypeName+

			QString(" value: ")+valuestr );

		std::cout<<"###Error: In WriteObIdToOMS "<<ObjID<<e.getDescription()<<std::endl;

	}



	_mutex_WriteObIdtoOMS->unlock();

}



void COmsApp::WriteObIdToOMSIfNotEqual (ObId ObjID,const char *  ATypeName,ObId value)

{	

	if( !ObjID ){  return;   }

	try{

		ObId tmp_ObId; 

		ReadObIdFromOMS (ObjID,ATypeName,&tmp_ObId );

		if ( tmp_ObId != value )

			WriteObIdToOMS (ObjID ,ATypeName , value );

	}catch( Exception &e )

	{

		std::cout<<"###Error: In WriteObIdToOMSIfNotEqual"<<ObjID<<e.getDescription()<<std::endl;

	}

}





//从oms实时库读浮点数

void COmsApp::ReadIntFromOMS (ObId ObjID,const char *  ATypeName,int* pvalue )

{

	if( !ObjID ){ return;  }

	

	_mutex_ReadIntfromOMS->lock();

	try{

		IntegerData data; 

		AType	anAType=_oms->matchAType(ATypeName); 	

		Request req( ObjID ,anAType ,  (Data*)&data);     

		_oms->read(&req,1); 

		*pvalue=(int)data;

	}



	catch( Exception &e )

	{

		std::cout<<"#####Error: In COmsApp::ReadIntFromOMS "<<ObjID<<e.getDescription()<<std::endl;

	}

	_mutex_ReadIntfromOMS->unlock();

}

void COmsApp::ReadObIdFromOMS (ObId ObjID,const char *  ATypeName,ObId* pvalue )

{

	if( !ObjID ){  return;  }

	_mutex_ReadObIdfromOMS->lock();

	try{

		LinkData data; 

		AType	anAType=_oms->matchAType(ATypeName); 	

		Request req( ObjID ,anAType ,  (Data*)&data);

		//std::cout<<"****Tips: COmsApp::ReadObIdFromOMS objId="<< ObjID<<" anAType="<< anAType<<std::endl;     

		_oms->read(&req,1); 

		*pvalue=(ObId)data;

		

	}catch( Exception &e )

	{

		std::cout<<"#####Error: COmsApp::ReadObIdFromOMS "<<ObjID<<e.getDescription()<<std::endl;

	}

	_mutex_ReadObIdfromOMS->unlock();

}

//从oms实时库读时间

void COmsApp::ReadTimeFromOMS (ObId ObjID,const char *  ATypeName,TimeData& pvalue )

{

	if( !ObjID ){  return;  }

	_mutex_ReadTimeDatafromOMS->lock();	

	try{

		TimeData data; 

		AType	anAType=_oms->matchAType(ATypeName); 	

		Request req( ObjID ,anAType ,  (TimeData*)&data);     

		_oms->read(&req,1); 



		pvalue = data;

		

	}catch( Exception &e )

	{

		std::cout<<"#####Error: In COmsApp::ReadTimeFromOMS "<<ObjID<<e.getDescription()<<std::endl;

	}

	_mutex_ReadTimeDatafromOMS->unlock();

}



int COmsApp::WriteTimeToOMS (ObId ObjID,const char * ATypeName,const TimeData& value )

{

	if( !ObjID ){  return 1;   }

	_mutex_WriteTimeToOMS->lock();



	try{

		AType	anAType=_oms->matchAType(ATypeName); 	

		Request req( ObjID ,anAType ,  (TimeData*)&value); 



		_oms->write(&req); 

	}

	catch( Exception &e )

	{

		char szTemp[40];

		sprintf(szTemp,"%lld",ObjID);

		TraceToFile1( QString(" Write TimeDataFromOMS error!\n objID: ")+ szTemp + QString(" attr: ")+

			ATypeName+ QString(" value: ") 

			+ QString::fromUtf8(value.convertToString(2).c_str() ) );

		

		std::cout<<"#####Error: In COmsApp::WriteTimeToOMS "<<ObjID<<e.getDescription()<<std::endl;

	}    

	_mutex_WriteTimeToOMS->unlock();

	return 0;

}



//从oms实时库读string

void COmsApp::ReadStringFromOMS(ObId ObjID,const char * ATypeName,OMString& str)

{

	if( !ObjID ) { return;  }

	_mutex_ReadStringfromOMS->lock();

	try{

		StringData data; 

		AType	anAType=_oms->matchAType(ATypeName); 	

		Request req( ObjID ,anAType ,  (Data*)&data);     

		_oms->read(&req,1); 

		str=(OMString)data;

		

	}catch( Exception &e )

	{

		std::cout<<"####Error: In COmsApp::ReadStringFromOMS"<<ObjID<<e.getDescription()<<std::endl;

	}

	_mutex_ReadStringfromOMS->unlock();

}



//从oms实时库读浮点数

void COmsApp::ReadFloatFromOMS (ObId ObjID,const char * ATypeName,float& value)

{

	if( !ObjID ){  return;  }

	_mutex_ReadFloatfromOMS->lock();

	try{

		FloatData data; 

		AType	anAType=_oms->matchAType(ATypeName); 	

		Request req( ObjID ,anAType ,  (Data*)&data);     

		_oms->read(&req,1); 

		value=(double)data;

	}catch( Exception &e )

	{

		std::cout<<"#####Error: In COmsApp::ReadFloatFromOMS() "<<ObjID<<e.getDescription()<<std::endl;

	}

	_mutex_ReadFloatfromOMS->unlock();

}



//从oms实时库读列表

void COmsApp::ReadContainerFromOMS (ObId ObjID,const char * ATypeName,ContainerData& value ) 

{

	if( !ObjID ){  return;   }

	_mutex_ReadContainerFromOMS->lock();

	try{

		ContainerData data; 

		AType	anAType=_oms->matchAType(ATypeName); 	

		Request req( ObjID ,anAType ,  (Data*)&data);     

		_oms->read(&req,1); 

		value=data;

	}catch( Exception &e )

	{

		std::cout<<"#####Error: In COmsApp::ReadContainerFromOMS() "<<ObjID<<e.getDescription()<<std::endl;

	}

	_mutex_ReadContainerFromOMS->unlock();

}

//写浮点数到oms实时库

void COmsApp::WriteFloatToOMS(ObId ObjID,const char * ATypeName,float value,bool IsSOE,timespec_t* writeTime)

{

	if( !ObjID ){  return;   }

	_mutex_WriteFloattoOMS->lock();

	//	cout<<"OBJID: "<<ObjID<<" Write float to OMS attr: "<<ATypeName <<" value: "<<value<<endl;

	try{ 

		FloatData data(value); 

		AType	anAType=_oms->matchAType(ATypeName);



		Request req;

		if (IsSOE)

		{//WG_NORMAL_WRITE

			req.set( ObjID ,anAType ,  (Data*)&data ,NULL,0,NEQ_TIME_CHECK,writeTime);

			req.setWriteTime(writeTime);

			// 		cout<<"^^^^^^^^^^^" <<writeTime->tv_sec<<endl;

		}

		else 

		{	req.set( ObjID ,anAType ,  (Data*)&data);     }  



		_oms->write(&req,1);  	

	}

	catch( Exception &e )

	{

		char szTemp[40]; 		sprintf(szTemp,"%lld",ObjID);

		char valuestr[40]; 		sprintf(valuestr,"%f",value);

		TraceToFile1( QString(" WriteFloatToOMS error!\n objID: ") + szTemp +

			QString(" attr: ")+ATypeName+ QString(" value: ")+valuestr);

		std::cout<<"#####Error: In COmsApp::WriteFloatToOMS() "<<ObjID<<e.getDescription()<<std::endl;

	}

	_mutex_WriteFloattoOMS->unlock();

}



//写string到oms实时库

void COmsApp::WriteStringToOMS(ObId ObjID,const char *  ATypeName,OMString  value)

{

	_mutex_WriteStringtoOMS->lock();

	Request req; 

	StringData data(value);

	AType	anAType=_oms->matchAType(ATypeName); 

	req.set( ObjID ,anAType ,  &data);

	try{    

		_oms->write(&req); 

	}

	catch( Exception &e )

	{

		char szTemp[40];

		sprintf(szTemp,"%lld",ObjID);

		TraceToFile1( QString(" WriteStringToOMS error!\n objID: ")+ szTemp +

			QString(" attr: ")+ATypeName+ QString(" value: ")

			+ QString::fromUtf8(value.c_str() ) );

		std::cout<<"#####Error: In COmsApp::WriteStringToOMS() "<<ObjID<<e.getDescription()<<std::endl;

	}

	_mutex_WriteStringtoOMS->unlock();

}





ObId* COmsApp::FindObjects(const char*  OTypeName,ObId ParentObId ,int& NumberOfObjects)

{

	QList<ObId> retList;

	ObId* pretId = NULL;

	try{

		OType type= _oms->matchOType(OTypeName) ;

		ContainerData data;

		ReadContainerFromOMS(ParentObId,"ChildrenList",data );

		int cntChild = data.getNumberOfElements();

		if( cntChild > 0 ){

			const ObId* pId = data.getObIds();

			for( int i=0;i<cntChild;i++ ){

				OType typeChild = _oms->extractOType( pId[i] );

				if( type == typeChild ){

					retList.append( pId[i] );

				}

			}



			int cntList = retList.count();

			NumberOfObjects = cntList;

			pretId = new ObId[ cntList ];

			for( int i=0;i<cntList;i++ ){

				pretId[i] = retList.at(i);

			}

		}

	}

	catch( Exception &e ){

		std::cout<<"###Error: In FindObjects "<<ParentObId<<e.getDescription()<<std::endl;

	}

	return pretId;

}

void COmsApp::deleteObject( ObId* pId, int cnt )//use with FindObject in pair

{

	if( NULL == pId ){

		return;

	}

	if( 0 == cnt ){

		return;

	}

	else if( 1 == cnt ){

		delete pId;

	}

	else if( cnt > 1){

		delete []pId;

	}

}

bool COmsApp::WriteFileToOMS(ObId objID, const char* ATypeName, OMString strFile)
{
	FileData data(strFile);
	try
	{
 		AType anAType = _oms->matchAType(ATypeName);
 		Request req(objID, anAType, (Data*)&data);
		_oms->write(&req,1);
	}
	catch(...){
		return false;
	}
	return true;
}



