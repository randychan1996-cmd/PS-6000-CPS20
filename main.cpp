///////////////////////////////////////////////////////

#include <QtGui>

#include "COmsApp.h"

#include "main.h" 



COmsApp *g_SApp=NULL;

CSimulator* g_pCSimulator = NULL;



//系统信号处理函数

extern "C" void sigtermHandler(int code)

	{	

	char szTemp[3];

	sprintf( szTemp,"%i",code);

	std::cout<< "****** Received a signal ! code="+OMString(szTemp)<<std::endl;	

	TraceToFile1(QString("Received a signal ! code=")+QString(szTemp) );

	if (code==SIGTERM /*SIGKILL*/ )

		{

		std::cout<< "****** Captured signal which is SIGKILL cause to exit application!"<<std::endl;

		TraceToFile1( QString("****** Captured signal which is SIGKILL cause to exit application!") );

		g_SApp->endSvc(); 

		}

	else 	if (code==SIGABRT)

		{

		std::cout<< "****** Captured signal which is SIGABRT cause to exit application!"<<std::endl;

		TraceToFile1( QString("****** Captured signal which is SIGABRT cause to exit application!") );

		g_SApp->endSvc(); 

		}

	else 	if (code==SIGTERM)

		{

		std::cout<< "****** Captured signal which is SIGTERM cause to exit application!"<<std::endl;

		TraceToFile1( QString("****** Captured signal which is SIGTERM cause to exit application!") );

		g_SApp->endSvc(); 

		}

	else 	if (code==SIGQUIT)

		{

		std::cout<< "****** Captured signal which is SIGQUIT cause to exit application!"<<std::endl;

		TraceToFile1( QString("****** Captured signal which is SIGQUIT cause to exit application!") ); 

		g_SApp->endSvc(); 

		}

	else if (code==SIGALRM)

		{

		signal(SIGALRM,SIG_IGN);

		TraceToFile1( QString("Captured a signal which is SIGALRM and ignored it!!!") );

		std::cout<<"Captured a signal which is SIGALRM and ignored it!!!"<<std::endl;

		}

	else if (code==SIGPIPE)

		{

		signal(SIGPIPE,SIG_IGN);

		TraceToFile1( QString("Captured a signal which is SIGPIPE and ignored it!!!") );

		std::cout<<"Captured a signal which is SIGPIPE and ignored it!!!"<<std::endl;

		}

	else{

		g_SApp->endSvc();

		}

	}

////////////////////////////////////////////////////////////

//写程序日志调试信息的函数

QMutex QMutex_DEBUG_FILE;



void TraceToFile1( const QString content,const QString sfilename)

{

	QMutex_DEBUG_FILE.lock();

	char path[CHARBUFSIZE]= {0};

	char *env = getenv("CPS_ENV");

	if (env) {

		strncat(path, env, CHARBUFSIZE);

	}

	strncat(path, "/data/log/", CHARBUFSIZE);



	QString filename("");

	filename.append(path);

	filename.append(sfilename);



	QFile oldfile( filename );

	QFile newfile;

	//file.SeekToEnd();

	//if ( (int)file.CurOffset()>10000000 )  //10M

	if( !oldfile.exists() )

	{

		if ( !oldfile.open( QIODevice::WriteOnly ) )

		{  std::cout<<"##Error: Open file "<<filename.toStdString()<<" failed!"<<std::endl;  }

	}



	if ( oldfile.size()>5000000 )  //10M

	{

		//str = " cp  "+filename+".old2 "+filename+".old3 ;";		

		//str+= " cp  "+filename+".old1 "+filename+".old2 ;";

		//str+= " cp  "+filename+"   "+filename+".old1 ;";

		//	if ( system( (const char*)str )!=-1 )

		//		file.Erase();



		//QFile file1(  );

		QFile::remove( QString("%1.old3").arg(filename) );

		QFile::rename( QString("%1.old2").arg(filename),QString("%1.old3").arg(filename) );

		QFile::rename( QString("%1.old1").arg(filename),QString("%1.old2").arg(filename) );



		if( QFile::rename( filename,QString("%1.old1").arg(filename) ) )

		{

			newfile.setFileName( filename );

			if ( !newfile.open( QIODevice::WriteOnly ) )

			{ std::cout<<"##Error: Open file "<<filename.toStdString()<<" failed!"<<std::endl; 

			/*newfile.close();*/}

		}

		//qDebug()<<"filename is"<<filename<<endl;

		std::cout<<"after operation fileanme is"<<( filename.toLocal8Bit().data() )<<std::endl;

	}



	newfile.setFileName( filename );

	if ( newfile.exists() )

	{

		QDateTime time( QDateTime::currentDateTime () );

		QString strTime = time.toString();



		QString qcontent( "\n*** " );

		qcontent.append( strTime );

		qcontent.append( " *** " );

		qcontent.append( content );

		//sprintf( szTemp,"%s",(const char*)content);

		if ( newfile.open ( QFile::WriteOnly | QFile::Append ) )

		{

			QTextStream out( &newfile );

			//QTextCodec *codec = QTextCodec::codecForName("GB18030-0");

			out.setCodec( QTextCodec::codecForLocale() );

			//QString qcontent = QString::fromStdString( content );

			out<<qcontent;

			newfile.close();

		}

	}

	QMutex_DEBUG_FILE.unlock();

}





const char *CPS_ONLINEADDITION_REMARK_STR = "2014-12-16 zhancg changed for responeId support.\n\
											 2017-04-27 luzhenjun changed for 104Remote data block";





static bool checkVersion(int argc, char *argv[]){

	for(int i = 0;i < argc;i++)

	{

		if(qstricmp(argv[i],"-v") == 0 ||

			qstricmp(argv[i],"version") == 0 ||

			qstricmp(argv[i],"-version") == 0 ||

			qstricmp(argv[i],"--version") == 0 )

		{

#if  defined(CPS_ONLINEADDITION_VERSION_STR)

				std::cout << "Version: " << CPS_ONLINEADDITION_VERSION_STR << std::endl;

				std::cout << "Remark : " << CPS_ONLINEADDITION_REMARK_STR << std::endl;

#else

				std::cout << "Version: " << "unknown"      << std::endl;

				std::cout << "Remark : " << CPS_ONLINEADDITION_REMARK_STR << std::endl;

#endif

				return true;

		}

	}

	return  false;

}



void loadTranslator()
{
	QLocale locale = QLocale::system();
	QString sz = locale.name();
	QTranslator* translator = new QTranslator;
	QString qmName = "dmsimulator_" + sz;
	char* env = getenv("CPS_ENV");
	QString pathName = QString( env ) + ("/resource/");
	translator->load( pathName+qmName  );
	g_SApp->installTranslator(translator);

	QTranslator* qttrans = new QTranslator;
	qmName = "qt_" + sz;
	qttrans->load( pathName+qmName  );
	g_SApp->installTranslator(qttrans);

}



#include "libProcMananger/libprocmanager.h"

int main(int argc, char *argv[])

{	

	if(checkVersion(argc,argv)){

		::exit(0);

		return 0;

	}



	StringOption stropt( "initstyle", "Database Testing,  yes | no", CPS_PERMITTED, CPS_PROHIBITED, "yes");



	StringOption*       pstringoption[2];

	pstringoption[0] = &stropt;

	OptionList optionList( (Option **)pstringoption, 1);



	g_SApp = new COmsApp( argc,argv ,sigtermHandler, optionList,RUNTIME_SCOPE,

				true,false,0,DatabaseApplication::SQL_OPTIONS_MANDATORY,"",true);



	loadTranslator();	



	g_pCSimulator = new CSimulator;

	g_pCSimulator->show();

	

	g_SApp->svc();

	g_SApp->blockSignals(true);



	delete g_pCSimulator;

	g_pCSimulator = NULL;



//	delete g_SApp;

	g_SApp = NULL;

	return 0;

}



