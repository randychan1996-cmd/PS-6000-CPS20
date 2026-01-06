#ifndef CSUBSTITUTE_H
#define CSUBSTITUTE_H

#include <QWidget>
#include <QTreeWidget>
#include <QMainWindow>
#include <QTimer>
#include <QMap>
#if QT_VERSION <= 0x040203 
#include <QTextEdit>
#else
#include <QPlainTextEdit>
#endif//
#include <QTableWidget>
#include <QToolBar>
#include <QPushButton>
#include <QTextStream>
#include <QLabel>
#include <QProgressBar>
#include <QDialog>
#include <QHBoxLayout>
#include <iostream>
#include <oms/oms_database.h>

#define DELAY_TIMER_EPASE 100

enum INFO_TYPE{
	INFO_TYPE_NORMAL = 0,
	INFO_TYPE_SUCC,
	INFO_TYPE_FAIL
};

typedef struct  _RemoteDpsPoint
{
	ObId remoteId;
	ObId linkId;
	int remoteIndex;
	int value;
	QString desc;
	QString linkDesc;
}RemoteDpsPoint;

typedef struct  _RemoteMvPoint
{
	ObId remoteId;
	ObId linkId;
	int remoteIndex;
	double value;
	QString desc;
	QString linkDesc;
}RemoteMvPoint;

typedef struct _PointInfo
{
	ObId remoteStationId;
	QList<ObId> channelId;
	QList<RemoteDpsPoint*> dpslist;
	QList<RemoteMvPoint*> mvlist;
}PointInfo;

typedef struct _PointTable
{
	QTableWidget* dpstable;
	QTableWidget* mvtable;
	ObId remoteStation;
}PointTable;

class CIniPoint
{
public:
	CIniPoint(){
		m_Id = 0;
		m_strtype = "";
		m_Value = "";
		m_ms = 0;
		m_test = 0;
		m_strDesc = "";
		m_strOrgValue = "";
		m_strGroup = "";
	}
	~CIniPoint(){}

	ObId  m_Id;
	QString m_strtype;
	QString m_Value;
	int   m_ms;
	int   m_test;
	
	QString m_strDesc;
	QString m_strOrgValue;
	QString m_strGroup;
};

typedef QList <CIniPoint* > PointList;

/////////////////////////////////////////////////////
class CSimGroup
{
public:
	CSimGroup() {
		m_strGroupName = "";
		m_nGroupId = 0;
	}
	~CSimGroup() {
		clear();
	}
public:
	void addPoint(CIniPoint* point){
		m_pointList.append(point);
	}
	void clear() {
		while( !m_pointList.isEmpty() ){
			delete m_pointList.takeFirst();
		}		
	}
public:
	QString m_strGroupName;
	int m_nGroupId;
	PointList m_pointList;
};
typedef QList<CSimGroup* > GroupList;
class CSimGroupList : public GroupList {
public:
	CSimGroupList() {};
	~CSimGroupList(){
		DeleteAll();
	}
public:
	CSimGroup* addGroup(int nGroupId){
		QList<CSimGroup*>::iterator i;
		for (i = begin(); i != end(); ++i){
			CSimGroup* group = *i;
			if(group->m_nGroupId==nGroupId){
				return group;
			}
		}
		CSimGroup* group = new CSimGroup();
		group->m_nGroupId = nGroupId;
		addGroup(group);
		return group;
	}
	PointList& GetGroupPoints(int nGroupId){
		QList<CSimGroup*>::iterator i;
		for (i = begin(); i != end(); ++i){
			CSimGroup* group = *i;
			if(group->m_nGroupId==nGroupId){
				return group->m_pointList;
			}
		}
		static PointList emptyList = PointList();
		return emptyList;
	}

	void addGroup(CSimGroup* group){
		append(group);
	}

	void DeleteAll() {
		while( !isEmpty() ){
			CSimGroup* group = takeFirst();
			group->clear();
			delete group;
		}		
	}
};
/////////////////////////////////////////////////////
class LogTableWidget : public QTableWidget
{
	Q_OBJECT
public:
	LogTableWidget(QWidget * parent = 0);
	~LogTableWidget();
public :
	void AddItem(QString strTime,QString strInfo,QString strIED,QString strLD,QString strDPCPoint,QString strDPSPoint,QString strExpValue,int type);
signals:
	void RightMouseClicked(QTableWidgetItem* item,const QPoint& point);

protected:
	virtual void mousePressEvent ( QMouseEvent * event );
};

////////////////////////////////////////////////////////////////////////////////////
class RelayItem
{
public:
	RelayItem() {itemId = 0LL;}
	~RelayItem() {clear();}

public:
    RelayItem* addItem(ObId id)
    {
		bool bFind = false;
		foreach(RelayItem* item,list){
			if(item->itemId==id){
				return item;
			}
		}
		if(!bFind){
			RelayItem* item = new RelayItem;
			item->itemId = id;
			list << item;
			return item;
		}
        return NULL;
	}
	void clear(){
		while(!list.isEmpty()){
			RelayItem* item = list.takeFirst();
			item->clear();
			delete item;
		}
	}
public:
	ObId itemId;
	QList<RelayItem*> list;
};
//////////////////////////////////////////////////////////////////////////////////////////
class XmlObject
{
public:
    QString                name;
    QString                text;
    QList<XmlObject*>      children;
    QMap<QString,QString>  attributes;
    XmlObject            * parent;

    XmlObject();
    XmlObject(const QString & s);
    XmlObject(const XmlObject * other);
    ~XmlObject();

    QString  attrib(const QString & name) const;
    QList<XmlObject*> findChildren(const QString & name);
    XmlObject* findChild(const QString & name);
    XmlObject* findChild(const QString & name,const QString & attr,const QString & value);
};
//////////////////////////////////////////////////////////////////////////////////////////
class SimConfHelper
{
public:
    static QList<XmlObject*> load(const QString & file);
    static XmlObject * loadXmlObject(const QString & file);
    static void save(const QString & fileName,const QList<XmlObject*> & objects);
    static void saveXmlObject(QString & content,XmlObject*  objects);
    static XmlObject * loadXmlObjectWithDom(const QString & file);
};
class XmlFileEditor : public QMainWindow
{
	Q_OBJECT
public:
	XmlFileEditor(QWidget *parent = 0, Qt::WindowFlags flags = 0);
	XmlFileEditor(QString fileName,QWidget *parent = 0, Qt::WindowFlags flags = 0);
	~XmlFileEditor() ;

public:
	bool open();
	bool open(QString fileName);
	bool save();
	void writeHelpFile(QTextStream & out);
	void setType(int type) {m_xmlType = type;}
protected:
	virtual void closeEvent ( QCloseEvent * event );

	QString m_strFileName;

private slots:
	void onOpen();
	void onSave();
	void onClose();
	void onXmlChanged();

private:
	void Initor();
private:
#if QT_VERSION <= 0x040203 
	QTextEdit* m_editor;
#else
	QPlainTextEdit* m_editor;
#endif
	QPushButton* m_btnSave;
	int m_xmlType;
};
class TreeWidget : public QTreeWidget
{
	Q_OBJECT
public:
	TreeWidget ( QWidget * parent = 0 ) : QTreeWidget(parent) {}

protected:
	virtual void mouseReleaseEvent ( QMouseEvent * me );
public:
signals:
	void rightClicked(QTreeWidgetItem* item,const QPoint& point);
};
///////////////////////////////////////////////////////////////////
class DelayWriteData
{
public:
	DelayWriteData(Database* db,ObId id,AType atype,Data* pData,WriteOptions opt= NORMAL_WRITE,int delaytime = 2000)//ms
	{
		_db = db;
		_id = id;
		_atype = atype;
		_opt = opt;
		_delaycounts = delaytime/DELAY_TIMER_EPASE;
		_pData = pData;
	}
	~DelayWriteData()
	{
		if(_pData)
			delete _pData;
		_pData = NULL;
	}

public:
	bool write(){
		_delaycounts--;
		if(_delaycounts <= 0){
			if(_pData && _db){
				try{
					_db->write(_id,_atype,_pData,_opt);
				}
				catch(Exception& e){
					std::cout << "DelayWriteData::write exception " << e.getDescription().c_str()<<std::endl;
				}
			}
			return true;
		}
		return false;
	}
public:
	Database* _db;
	ObId _id;
	AType _atype;
	Data* _pData;
	WriteOptions _opt;
	int _delaycounts;//delay counts
};
//////////////////////////////////////////////////////////////////////////////////////////
class CycleFaultWindow : public QMainWindow
{
Q_OBJECT
public:
	CycleFaultWindow(QWidget * parent = 0, Qt::WindowFlags flags = 0);
	~CycleFaultWindow();
public:
	void Initor();

public slots:
	void onAdd();
	void onDel();
	void onClear();

	void onStart();
	void onStop();
	void onSave();
	void onLoad();

	void onTimeout();

	void onContentChanged(QTreeWidgetItem *, int);
	void onContentChanged(bool);

protected:
	bool StartNext();

	int m_nIndex;
	int m_nLoop;
private:
	TreeWidget* pTree;
	QAction* actAdd;
	QAction* actDelete;
	QAction* actClear;

	QAction* actStart;
	QAction* actStop;
	QAction* actSave;
	QAction* actLoad;

	QLineEdit* lineTimeEpase;
	QProgressBar*	progressBar;
	QLabel* labelMsg;
	QTimer* timer;
	int m_timeCount;

};
//////////////////////////////////////////////////////////////////////////////////////////
class CSimulator : public QMainWindow
{
Q_OBJECT
public:
	CSimulator();
	~CSimulator();
	
	void layoutUI();
	
	void createMenuToolbar();
	void rowPointChange( ObId id, const Notification* notif,void* clientdata );
	void DoControl( ObId id, const Notification* notif );
	void DoRelay( ObId id, const Notification* notif);
	void DoSetPoint( ObId id, const Notification* notif);
	void DoTapChange( ObId id, const Notification* notif);
	void DoProtManager( ObId id, const Notification* notif);
	void DoSPGPointRelay( ObId id, const Notification* notif);

	bool doDownloadValue(ObId id);
	bool doCallFaultFile(ObId id,int nTrigger,int responseId);
	bool doFaultSimpleReport(ObId id,OMString fileName);

	bool IsSimulatorControl(ObId id);
	void TraceLogInfo(QString strLogInfo,ObId id = 0LL,int type = INFO_TYPE_NORMAL,QString expValue = QString());
	void GetRelayItems(RelayItem& rlyItem);
	QString GetIconString(ObId id);
	QString GetIconString(OType otype);
	void InitRelayTree(RelayItem& rlyItem);

	void InitFaultTree();

	void CancelFaultNotify();

	QString GetStringByTriggerValue(int trigger);

	bool setCheckGroups(QStringList& list);

public slots:
	void onReloadRelays();
	void onReloadFault();

public:
	PointList  m_taskPointList;
	CSimGroupList m_groupList_T;
	CSimGroupList* m_groupList;
	
	TreeWidget*  pTree;
	TreeWidget*  m_pRelayTree;
	QList<QTreeWidgetItem* > m_relayLinkedValueItem;
	
	QTimer*		  m_timer;
	QTimer*		  m_ldCommStateTimer;
	QTimer*		  m_relayLinkedValueTimer;
	int			  m_cnt;
	int			  m_total;
	QMap<ObId,ObId> m_relayMap; 
	bool		  m_bSimRelayEnabled;
	bool		  m_bStartedFaultSim;
	bool		  m_bPaused ;
	OMSTime		  m_faultTime;
	QList<DelayWriteData*> m_delayWrites;
	QList<PointInfo*> pointinfo;
private:

	void readSetting();
	void readXmlSetting();
	void saveXmlSetting();

	void readRelaySetting();
	void readXmlRelaySetting();
	void saveXmlRelaySetting();

	void startSimulator();
	void stopSimulator();
	void resetSimulator(PointList& list);

	bool checkSelected(PointList& list);//at least 1 test selected
	void refreshCurValue();
	
	void clearBackGroundColor();
	QTreeWidgetItem* getRowBylpPointer( qulonglong );
	
	void registerChangeNotification();
	void registerRelayNotification();

	void resetExecuteState(ObId logicalDeviceId);

	virtual void closeEvent ( QCloseEvent * event );

	//add by tcj for lyg
	bool sortList(QList<RemoteDpsPoint* >& list);
	bool sortList(QList<RemoteMvPoint* >& list);
	bool ObId_Is_OType_Of(ObId obid,OType ot);
	bool generateXMLFile();
	void setTableVisible(ObId remoteId, short index);
public slots:
	void onStart();
	void onStop();
	void onReset();

private slots:
	void onPause();
	void onRefresh();
	void onClose();
	void onAbout();
	void onLogInfo();
	void onAboutShowViewMenu();
	void onAboutShowEditMenu();
	void onShowToolBar();
	void onTimeout();
	void onClear();
	void onHelp();
	void onEnableSimRelay();
	void onEditFaultXml();
	void onEditRelayXml();
	void onIniFaultConvertToXml();
	void onWriteDelays();
	void onCycleWindow();

	void onSetData();
	void onDataBlock();
	void onTreeClicked(QTreeWidgetItem* witem);
	void onTableCellChanged(int row, int col);

	void onTableMenu(QTableWidgetItem* ,const QPoint& );

	void onCheckLdCommState();
	void onUpdateRelayLinkedValue();

	void onRelayRightClicked(QTreeWidgetItem * item, const QPoint& point);
	void onFaultRightClicked(QTreeWidgetItem * item, const QPoint& point);

private:
	QAction* actStart;
	QAction* actStop;
	QAction* actPause;
	QAction* actReset;
	QAction* actRefresh;
	QAction* actClose;
	QAction* actAbout;
	QAction* actFaultToolBar;
	QAction* actRelayToolBar;
	QAction* actLogInfo;
	QAction* actCycleWindow;
	QAction* actClear;
	QAction* actHelp;
	QAction* actEnableSimRelay;
	QAction* actEditFaultXml;
	QAction* actEditRelayXml;
	QAction* actReloadRelays;
	QAction* actReloadFault;
	QAction* actIniFaultConvertToXml;

	QAction* actSetData;
	QAction* actDataBlock;

	QToolBar* m_faultToolBar;
	QToolBar* m_relayToolBar;

	LogTableWidget* m_logWidget;
	QMainWindow* pTreeMainWnd;
	QMainWindow* pRelayMainWnd;

	XmlFileEditor* m_xmlEditor;
	QMainWindow* m_helpWindow;
	CycleFaultWindow* m_pCycleWindow;

	QList<PointTable *> m_pPointTable;
	/*QDialog* dialog;*/
	QWidget* dialog;
	QHBoxLayout* layout;

	ObId m_currentRemote;
	short m_index;

};

#endif //CSUBSTITUTE_H
