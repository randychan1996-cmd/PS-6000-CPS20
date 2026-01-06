/////////////////////////////////
#include <iostream>
#include <QtGui>
#include <QDomDocument>
#include <QTableWidget>
#include "oms/object_type.h"     // ObjectType class.

#include "CSimulator.h"
#include "COmsApp.h"
#include "highlighter.h"
#include "variantdelegate.h"

extern CSimulator* g_pCSimulator;

OType g_otLogicalDevice = 0;
OType g_otIED = 0;
OType g_otSubStation = 0;

OType g_otMVPoint = 0;
OType g_otSPGPoint = 0;

AType g_atDevManagementTrigger;
AType g_atDevManagementResult;
AType g_atRequestId;
AType g_atResponseId;

OType g_otDPSPoint = 0;
AType g_atFieldState = 0;
AType g_atFieldValue = 0;
AType g_atSOEState = 0;

OType g_otDPCPoint = 0;
AType g_atDPCSelect = 0;
AType g_atDPCOperate = 0;
AType g_atDPCCancel = 0;
AType g_atExpectValue = 0;

////////////////////////
OType g_otAPCPoint = 0;
AType g_atAPCFloatSelect = 0;
AType g_atAPCFloatOperate = 0;
AType g_atAPCFloatCancel = 0;
AType g_atAPCExpectValue = 0;
AType g_atAPCIntSelect = 0;
AType g_atAPCIntOperate = 0;
AType g_atAPCIntCancel = 0;
OType g_otINSPoint = 0;
AType g_atINSFieldState = 0;
////////////////////////////
OType g_otBSCPoint = 0;
AType g_atBSCSelect = 0;
AType g_atBSCOperate = 0;
AType g_atBSCCancel = 0;
AType g_atPosValue = 0;
AType g_atPosValueSource = 0;
AType g_atExpectPosValue = 0;
////////////////////////////////
AType g_atSPGSelect = 0;
AType g_atSPGOperate = 0;
AType g_atSPGCancel = 0;
////////////////////

AType g_atExecuteState = 0;
AType g_atControlResult = 0;
AType g_atDPSPointLink = 0;
AType g_atMVPointLink = 0;

AType g_atParentLink = 0;
AType g_atName = 0;

AType g_atCommStateA = 0;
AType g_atCommStateB = 0;

#define LOOP_TIMER_EPALSE 10

enum CONTROLRESULT_VALUE{
	CONTROL_SELECT_SUCC = 0,
	CONTROL_SELECT_FAIL,
	CONTROL_SELECT_TIMEOUT,

	CONTROL_OPERATE_SUCC,
	CONTROL_OPERATE_FAIL,
	CONTROL_OPERATE_TIMEOUT,

	CONTROL_CANCEL_SUCC,
	CONTROL_CANCEL_FAIL,
	CONTROL_CANCEL_TIMEOUT,
	CONTROL_COMM_DISCONNECT,
	CONTROL_OPER_CONFECT,
	CONTROL_TASK_TIMEOUT,
	CONTROL_BSC_OPER_SUCC,
	CONTROL_BSC_OPER_FAIL,
	CONTROL_BSC_STOP_SUCC,
	CONTROL_BSC_STOP_FAIL
};
enum xml_type_define{
	XML_TYPE_NONE = 0,
	XML_TYPE_FAULT,
	XML_TYPE_RELAY
};

enum TRIGGER_RESULT{
	TRIGGER_RESULT_SUCC = 0,
	TRIGGER_RESULT_FAIL,
	TRIGGER_RESULT_COMMFAIL,
	TRIGGER_RESULT_TIMEOUT,
	TRIGGER_RESULT_PRIERROR,
	TRIGGER_RESULT_FILE_SUCC,
	TRIGGER_RESULT_FILE_FAIL,
	TRIGGER_RESULT_COMMFAIL2,
	TRIGGER_RESULT_TIMEOUT2
};

bool intOTypeATypes(Database* db){
	if(db){
		try{
			g_otLogicalDevice = db->matchOType("LogicalDevice");
			g_otIED = db->matchOType("IED");

			g_otMVPoint = db->matchOType("MVPoint");
			g_otSPGPoint = db->matchOType("SPGPoint");

			g_atDevManagementTrigger = db->matchAType("DevManagementTrigger");
			g_atDevManagementResult = db->matchAType("DevManagementResult");
			g_atRequestId = db->matchAType("RequestId");
			g_atResponseId = db->matchAType("ResponseId");

			g_otDPSPoint = db->matchOType("DPSPoint");
			g_atFieldState = db->matchAType("FieldState");
			g_atFieldValue = db->matchAType("FieldValue");
			g_atSOEState = db->matchAType("SOEState");

			g_otDPCPoint = db->matchOType("DPCPoint");
			g_atDPCSelect = db->matchAType("DPCSelect");
			g_atDPCOperate = db->matchAType("DPCOperate");
			g_atDPCCancel = db->matchAType("DPCCancel");

			//////////////////////////////////////////////////////
			g_otAPCPoint = db->matchOType("APCPoint");
			g_atAPCFloatSelect = db->matchAType("APCFloatSelect");
			g_atAPCFloatOperate = db->matchAType("APCFloatOperate");
			g_atAPCFloatCancel = db->matchAType("APCFloatCancel");
			
			g_atAPCIntSelect = db->matchAType("APCIntSelect");
			g_atAPCIntOperate = db->matchAType("APCIntOperate");
			g_atAPCIntCancel = db->matchAType("APCIntCancel");

			g_atAPCExpectValue = db->matchAType("APCExpectValue");
			g_otINSPoint = db->matchOType("INSPoint");
			g_atINSFieldState = db->matchAType("INSFieldState");
			//////////////////////////////////////////////////////
			g_otBSCPoint = db->matchOType("BSCPoint");
			g_atBSCSelect = db->matchAType("BSCSelect");
			g_atBSCOperate = db->matchAType("BSCOperate");
			g_atBSCCancel = db->matchAType("BSCCancel");
			g_atPosValue = db->matchAType("PosValue");
			g_atPosValueSource = db->matchAType("PosValueSource");
			g_atExpectPosValue = db->matchAType("ExpectPosValue");
			
			///////////////////////////////////////////////////////
			g_atSPGSelect = db->matchAType("SPGSelect");
			g_atSPGOperate = db->matchAType("SPGOperate");
			g_atSPGCancel = db->matchAType("SPGCancel");
			//////////////////////////////////////////////////////
			g_atExecuteState = db->matchAType("ExecuteState");
			g_atControlResult = db->matchAType("ControlResult");
			g_atDPSPointLink =  db->matchAType("DPSPointLink");
			g_atMVPointLink	=   db->matchAType("MVPointLink");
			g_atExpectValue = db->matchAType("ExpectValue");

			g_atParentLink = db->matchAType("ParentLink");
			g_atName = db->matchAType("Name");

			g_atCommStateA = db->matchAType("CommStateA");
			g_atCommStateB = db->matchAType("CommStateB");
		}
		catch(Exception& e){
			std::cout << "intOTypeATypes Exception: "<<e.getDescription().c_str() << std::endl;
			return false;
		}
		try{
			g_otSubStation = db->matchOType("SubStation");
		}
		catch(Exception& e){
			g_otSubStation = 0;
		}
		return true;
	}
	return false;
}

void PointStateChangeCallback( const  Notification* notif, void* clientdata )
{
	ObId  objectId = notif->getObId ();
	const Data* data =  (notif->getData());
	ACE_DEBUG ((LM_INFO,  ACE_TEXT ("(%P) %D %n OMS Callbacked, Object Id is: %Q, Data is: %s\n"), objectId, \
		QString::fromUtf8(OMString(*data).c_str()).toLocal8Bit().constData()));
	if( g_pCSimulator)
	{
		g_pCSimulator->rowPointChange( objectId, notif,clientdata ); 
	}
}
void ControlPointCallback( const  Notification* notif, void* clientdata )
{
	ObId  objectId = notif->getObId ();
	const IntegerData* data =  (IntegerData*) (notif->getData());
	int result = (int)(*data);
	ACE_DEBUG ((LM_INFO,  ACE_TEXT ("(%P) %D %n  ControlPointCallback Callbacked, Object Id is: %Q, Data is: %d\n"), objectId, result));
	CSimulator* interf = (CSimulator*)clientdata;
	if( interf)
	{
		interf->DoControl( objectId, notif );
	}
}
/////////class LogTableWidget///////////
LogTableWidget::LogTableWidget(QWidget* parent)
:QTableWidget(parent)
{
    QStringList labels;
    labels << tr("Time")<<tr("Information") << tr("IED Name") << tr("LD Name") << tr("Point Name") <<tr("Linked Point Name") << tr("Expect Value") ;
	setAlternatingRowColors(true);
    setColumnCount(7);
    setHorizontalHeaderLabels(labels);
    horizontalHeader()->resizeSection(0, 180);
    horizontalHeader()->resizeSection(1, 220);
	horizontalHeader()->resizeSection(2, 100);
    horizontalHeader()->resizeSection(3, 100);
	horizontalHeader()->resizeSection(4, 140);
	horizontalHeader()->resizeSection(5, 140);
	horizontalHeader()->resizeSection(6, 100);
	this->setIconSize(QSize(20,20));
	setSelectionMode(QAbstractItemView::SingleSelection);
	setSelectionBehavior(QAbstractItemView::SelectRows);
	setEditTriggers(QAbstractItemView::NoEditTriggers);
}
LogTableWidget::~LogTableWidget()
{
}
void LogTableWidget::mousePressEvent(QMouseEvent * event ){
	if(event && (event->button() == Qt::RightButton)){
        QPoint p = event->pos();
        QTableWidgetItem* item = itemAt(p); 
		//if(item)
		{
			emit RightMouseClicked(item,event->globalPos());
		}
	}
	return QTableWidget::mousePressEvent(event);
}
void LogTableWidget::AddItem(QString strTime,QString strInfo,QString strIED,QString strLD,QString strDPCPoint,QString strDPSPoint,QString strExpValue,int type){
	while(this->rowCount() > 500){
		this->removeRow(this->rowCount()-1);
	}
	this->insertRow(0);
	QIcon icon(":/images/info.png");;
	if(type == INFO_TYPE_SUCC){
		icon = QIcon(":/images/oper_succ.png");
	}
	else if(type == INFO_TYPE_FAIL){
		icon = QIcon(":/images/oper_fail.png");
	}
	this->setItem(0,0,new QTableWidgetItem(icon,strTime));
	this->setItem(0,1,new QTableWidgetItem(strInfo));
	this->setItem(0,2,new QTableWidgetItem(strIED));
	this->setItem(0,3,new QTableWidgetItem(strLD));
	this->setItem(0,4,new QTableWidgetItem(strDPCPoint));
	this->setItem(0,5,new QTableWidgetItem(strDPSPoint));
	this->setItem(0,6,new QTableWidgetItem(strExpValue));
}

//////////////////////////////////////////////////////////////////////////////
//
// class XmlObject
//

XmlObject::XmlObject()
    : parent(0)
{
}

XmlObject::XmlObject(const QString & s)
    : parent(0)
{
    name = s ;
}


XmlObject::XmlObject(const XmlObject * other)
{
    name       = other->name;
    text       = other->text;
    attributes = other->attributes;

    foreach(XmlObject * child,other->children)
    {
        XmlObject * obj = new XmlObject(child);
        obj->parent = this;
        children.append(obj);
    }
}

XmlObject::~XmlObject()
{
    qDeleteAll(children);
}


QString  XmlObject::attrib(const QString & name) const
{
    QMap<QString,QString>::const_iterator iter = attributes.find(name);
    if(iter == attributes.end()) return QString::null;

    return iter.value();
}

QList<XmlObject*> XmlObject::findChildren(const QString & name)
{
    QList<XmlObject*> list;
    foreach(XmlObject * child,children)
    {
        if(child->name == name)
            list += child;
    }
    return list;
}

XmlObject* XmlObject::findChild(const QString & name)
{
    foreach(XmlObject * child,children)
    {
        if(child->name == name)
            return child;
    }
    return 0;
}

XmlObject* XmlObject::findChild(const QString & name,const QString & attr,const QString & value)
{
    foreach(XmlObject * child,children)
    {
        if( (child->name == name) && (child->attrib(attr) == value) )
            return child;
    }
    return 0;
}

//////////////////////////////////////////////////////////////////////////////////////////
//
// class SimConfHelper
//

QList<XmlObject*> SimConfHelper::load(const QString & fileName)
{
	QList<XmlObject*> list;
#if QT_VERSION <= 0x040203 
	XmlObject* xmlObject = loadXmlObjectWithDom(fileName);
	if(xmlObject) list.append(xmlObject);
#else
    QFile file(fileName);
    if(!file.open(QFile::ReadOnly | QFile::Text)) return list;

    QXmlStreamReader reader;
    reader.setDevice(&file);

    XmlObject * parent  = 0;
    XmlObject * current = 0;
    while(!reader.atEnd())
    {
        QXmlStreamReader::TokenType token = reader.readNext();
        if(reader.isStartElement())
        {
            current = new XmlObject();
            current->parent = parent;
            current->name   = reader.name().toString();

            if(parent)
                parent->children.append(current);
            else
                list.append(current);
            QXmlStreamAttributes attributes = reader.attributes();

            for(int i = 0; i < attributes.count();i++)
            {
                QXmlStreamAttribute attrib = attributes.at(i);

                current->attributes.insert(attrib.name().toString(),attrib.value().toString());
            }
            parent = current;
        }
        else if(reader.isEndElement())
        {
            parent = parent->parent;
        }
        else if(token == QXmlStreamReader::Characters)
        {
            if(parent)
            {
                QString text = reader.text().toString().trimmed();
                if(!text.isEmpty())
                {
                    parent->text = reader.text().toString();
                    parent->attributes.insert("value",text);
                }
            }
        }
    }
#endif//QT_VERSION
	return list;

}

XmlObject * SimConfHelper::loadXmlObject(const QString & file)
{
    QList<XmlObject*> xmlObjects = load(file);
    if(xmlObjects.isEmpty()) return 0;

    return xmlObjects.first();
}
void SimConfHelper::save(const QString & fileName,const QList<XmlObject*> & objects)
{
    QString content;

    foreach(XmlObject * child,objects)
    {
        saveXmlObject(content,child);
    }

    QFile file(fileName);
    if(!file.open(QIODevice::WriteOnly|QIODevice::Text)) return;

    file.write(content.toUtf8());
    file.close();

}


void SimConfHelper::saveXmlObject(QString & content,XmlObject*  object)
{
    content += QString("<%1").arg(object->name);
    QMap<QString,QString>::const_iterator iter = object->attributes.begin();

    for(;iter != object->attributes.end();iter++)
    {
        //if(iter.key() == "value") continue;

        content += QString(" %1=\"%2\"").arg(iter.key()).arg(iter.value());
    }

    if(object->children.count() < 1)
    {
        if(object->text.isEmpty())
            content += "/>\n";
        else
            content += QString(">%1</%2>\n").arg(object->text).arg(object->name);
    }
    else
    {
        content += ">\n";
        foreach(XmlObject * child,object->children)
        {
            saveXmlObject(content,child);
        }
        content += QString("</%1>\n").arg(object->name);
    }
}

static XmlObject * elementToXmlObject(QDomElement * element)
{
    XmlObject * object = new XmlObject(element->tagName());
    object->text = element->text();
    QDomNamedNodeMap attrs = element->attributes();
    for(int i = 0; i < attrs.count();i++)
    {
        QDomNode item = attrs.item(i);
        object->attributes.insert(item.nodeName(),item.nodeValue());
    }
    return object;
}

static void iterateElements(QDomElement * e,XmlObject * parent)
{
    QDomElement child = e->firstChildElement();
    while(!child.isNull())
    {
        XmlObject * obj = elementToXmlObject(&child);
        parent->children +=  obj;
        obj->parent = parent;
        iterateElements(&child,obj);
        child = child.nextSiblingElement();
    }
}

XmlObject * SimConfHelper::loadXmlObjectWithDom(const QString & fileName)
{
    QFile file(fileName);
    if(!file.open(QFile::ReadOnly | QFile::Text)) return 0;
    QByteArray buffer = file.readAll();
    file.close();

    QDomDocument document;
    document.setContent(buffer);
    QDomElement  element = document.documentElement();
    XmlObject * root = elementToXmlObject(&element);

    iterateElements(&element,root);

    return root;
}

///////////////////////////////////////////////////////////////////
// class XmlFileEditor
//
XmlFileEditor::XmlFileEditor(QWidget *parent, Qt::WindowFlags flags )
	:QMainWindow(parent,flags)
{
	Initor();
	m_strFileName = "";
}
XmlFileEditor::XmlFileEditor(QString fileName,QWidget *parent, Qt::WindowFlags flags )
	:QMainWindow(parent,flags)
{
	Initor();
	m_strFileName = fileName;
}
XmlFileEditor::~XmlFileEditor()
{
}

void XmlFileEditor::Initor(){

	QWidget* widget = new QWidget(this);
#if QT_VERSION <= 0x040203 
	m_editor = new QTextEdit(widget);
#else
	m_editor = new QPlainTextEdit(widget);
#endif//
	QFontMetrics ftm(m_editor->font());
	m_editor->setTabStopWidth(ftm.width("    "));
	m_editor->setWordWrapMode(QTextOption::NoWrap);
  	XmlSyntaxHighlighter* phi1 = new XmlSyntaxHighlighter(m_editor->document());
	m_btnSave = new QPushButton(QIcon(":/images/save.png"),tr("Save"),widget);
	QPushButton* btnClose = new QPushButton(QIcon(":/images/close.png"),tr("Close"),widget);
	m_btnSave->setShortcut(QKeySequence::Save);
	connect(m_editor,SIGNAL( textChanged () ),this,SLOT( onXmlChanged() ) );

	connect(m_btnSave,SIGNAL( clicked(bool) ),this,SLOT( onSave() ) );
	connect(btnClose,SIGNAL(clicked(bool) ),this,SLOT( onClose() ) );

	QGridLayout*  mainlayout = new QGridLayout;
	mainlayout->addWidget(m_editor,0,0,10,10);
	mainlayout->addWidget(m_btnSave,11,8,1,1);
	mainlayout->addWidget(btnClose,11,9,1,1);

	widget->setLayout(mainlayout);
	
	setCentralWidget(widget);

	setWindowTitle(tr("xml editor"));
	resize(780,500);
}

bool XmlFileEditor::open(QString fileName ){
	m_strFileName = fileName;
	return open();
}
void XmlFileEditor::writeHelpFile(QTextStream & out){
	out.setCodec("UTF-8");
	if(m_xmlType == XML_TYPE_RELAY){
		out << "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n";
		out << "<!--only support LogicalDevice and IED/SubStation.the description can be ignored.-->\n";
		out << "<dmrelays>\n";
		out << "    <!--  <relay objectid=\"107374184655\" description=\"LogicalDevice\"/>  -->\n"; 
		out << "</dmrelays>\n";
		out.flush();
	}
	else if(m_xmlType == XML_TYPE_FAULT){
		out << "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n";
		out << "<!--the @ms is wait time span,unit is \"ms\". the description can be ignored.-->\n";
		out << "<dmsimulator>\n";

		QString strText( tr("test %1").arg(1) );
		out << "    <<group name=\"" << strText <<"\"" << " description=\"Fault 1 Transient fault.\"\n";
		out << "        <!--  <item atype=\"FieldState\"" \
			<< " objectid=\"133144125538\"" \
			<< " value=\"0\"" \
			<< " ms=\"1000\""\
			<< " description=\"FTU183 S1 Break Trip.\"/>  -->\n";
		out << "    </group>\n";

		strText = QString( tr("test %1").arg(2) );
		out << "    <group name=\"" << strText <<"\"" << " description=\"Fault 2 branch fault.\">\n";
		out << "        <!--  <item atype=\"FieldState\"" \
			<< " objectid=\"133144125532\"" \
			<< " value=\"0\"" \
			<< " ms=\"1000\""\
			<< " description=\"S1-2 Break Trip.\"/>  -->\n";
		out << "    </group>\n";
		out << "</dmsimulator>\n";
		out.flush();
	}
}
bool XmlFileEditor::open(){
	if(m_strFileName.isEmpty())
		return false;
	QFile file(m_strFileName);
	if(!file.exists()){
		if(0 == file.open(QIODevice::WriteOnly|QIODevice::Truncate|QIODevice::Text)){
			return false;
		}
		QTextStream out(&file);
		writeHelpFile(out);
		file.close();
	}
	m_btnSave->blockSignals(true);
	m_editor->setPlainText("");
	if(0 != file.open(QIODevice::ReadOnly|QIODevice::Text))
	{
		QTextStream in(&file);
		in.setCodec("UTF-8");
		m_editor->setPlainText(in.readAll());
		file.close();
		m_btnSave->setEnabled(false);
		m_btnSave->blockSignals(false);
		return true;
	}
	m_btnSave->setEnabled(false);
	m_btnSave->blockSignals(false);
	QMessageBox::information(this,tr("tips"),tr("open xml file :%1 failed.").arg(m_strFileName));
	return true;
}
bool XmlFileEditor::save(){
	if(m_strFileName.isEmpty())
		return false;
	QFile file(m_strFileName);
	if(!file.exists()){
		return false;
	}
	if(0 != file.open(QIODevice::ReadWrite|QIODevice::Truncate|QIODevice::Text))
	{
		QTextStream out(&file);
		out.setCodec("UTF-8");
		out << m_editor->toPlainText();;
		out.flush();
		file.close();
		m_btnSave->setEnabled(false);
		if(m_xmlType == XML_TYPE_FAULT||m_xmlType == XML_TYPE_RELAY){
			if(QMessageBox::question(this,tr("info"),tr("make effect now?"),QMessageBox::Yes|QMessageBox::No)==QMessageBox::Yes){
				if(m_xmlType == XML_TYPE_FAULT){
					if(g_pCSimulator){
						g_pCSimulator->onReloadFault();
					}
				}
				else if(m_xmlType == XML_TYPE_RELAY){
					if(g_pCSimulator){
						g_pCSimulator->onReloadRelays();
					}
				}
			}
		}
		return true;
	}
	else{
		QMessageBox::warning(this,tr("warning"),tr("save xml file: %1 failed.").arg(m_strFileName));
		return false;
	}
}
void XmlFileEditor::onXmlChanged(){
	m_btnSave->setEnabled(true);
}

void XmlFileEditor::onOpen(){
	open();
}
void XmlFileEditor::onSave(){
	save();
}

void XmlFileEditor::onClose(){
	if(m_btnSave->isEnabled()){
		int ret = QMessageBox::warning(this,tr("warning"),tr("file contents changed,need save?"),QMessageBox::Yes|QMessageBox::No|QMessageBox::Cancel);
		if(QMessageBox::Yes == ret){
			save();
		}
		else if(QMessageBox::Cancel == ret){
			return;
		}
	}
	m_editor->setPlainText("");
	m_strFileName = "";
	hide();
}
void XmlFileEditor::closeEvent ( QCloseEvent * event ){
	event->ignore();
	onClose();
}
///////////////////////////////////////////////////////////////////
// class TreeWidget
//
void TreeWidget::mouseReleaseEvent( QMouseEvent * me ){

	if(me->button() == Qt::RightButton){
		QPoint p = me->pos();
		QTreeWidgetItem* item = itemAt(p);
		emit rightClicked(item,me->globalPos());
	}
	return QTreeWidget::mouseReleaseEvent(me);
}

///////////////////////////////////////////////////////////////////
// class CSimulator
//
void CSimulator::readSetting()
{
	return readXmlSetting();
	/**
	Database* pdatabase = g_SApp->getDatabase();
	if( NULL == pdatabase ){
		return;
	}
	m_groupList->DeleteAll();

	char* env = getenv( "CPS_ENV" );
	QString strEnv( env );
	QString fileName( strEnv + "/etc/dmsimulator.ini" );
	QSettings settings(fileName, QSettings::IniFormat);
	QList<CIniPoint*> list;
	QStringList strList0 = settings.childGroups();
	foreach (QString strGroup, strList0 ) {

		std::cout<<"**group is  "<<strGroup.toLocal8Bit().data()<<std::endl;
		settings.beginGroup( strGroup );

		{

			ObId pointId = settings.value("/ObjectId").toLongLong(); 
			QString strype = settings.value("/Atype").toString(); 
			QString sValue = settings.value("/Value").toString(); 
			int ims = settings.value("/ms").toInt(); 
			int itest = settings.value("/test").toInt(); 
			
			CIniPoint* pIniPoint = new CIniPoint;
			pIniPoint->m_Id = pointId;
			pIniPoint->m_strtype = strype;
			pIniPoint->m_Value = sValue;
			pIniPoint->m_ms = ims;
			pIniPoint->m_test = itest;
			strGroup = strGroup.trimmed();
			pIniPoint->m_strGroup = strGroup;
			
			try{
				AType atType = pdatabase->matchAType(strype.toStdString().c_str());
				Data* pData = pdatabase->createData(atType);
				pdatabase->read(pointId,atType,pData);
				pIniPoint->m_strOrgValue = QString::fromUtf8(OMString(*pData).c_str());
				delete pData;
			}
			catch( Exception & e ){
				std::cout<<"Exception when read or value, "<<e.getDescription()<<std::endl;
			}
			
			CSimGroup* group = m_groupList->addGroup(itest);
			if(group->m_strGroupName.isEmpty()){
				group->m_strGroupName = tr("test %1").arg(itest);
			}
			group->addPoint(pIniPoint);
			list << pIniPoint;
		}

		settings.endGroup();
	}
	/**/
}
void CSimulator::readXmlSetting()
{
	Database* pdatabase = g_SApp->getDatabase();
	if( NULL == pdatabase ){
		return;
	}
	
	m_groupList->DeleteAll();
	char* env = getenv( "CPS_ENV" );
	QString strEnv( env );
	QString fileName( strEnv + "/etc/dmsimulator.xml" );

    XmlObject * xmlObject = SimConfHelper::loadXmlObject(fileName);
	if(!xmlObject)
		return;

	XmlObject* dmsimulator = xmlObject;
	if( dmsimulator->name != "dmsimulator"){
		dmsimulator = xmlObject->findChild("dmsimulator");
	}
    if(dmsimulator){
		if( dmsimulator->name == "dmsimulator") {
			int itest = 0; 
			foreach(XmlObject * group,dmsimulator->children)
			{
				ObId pointId = 0LL; 
				QString strype = ""; 
				QString sValue = "0"; 
				QString sDesc = ""; 
				int ims = 0; 
				if(!group->children.isEmpty())
				{
					itest++;
					CSimGroup* lpGroup = new CSimGroup();
					lpGroup->m_nGroupId = itest;
					lpGroup->m_strGroupName = group->attrib("name");
					std::cout << "Group name = " << lpGroup->m_strGroupName.toLocal8Bit().data() << std::endl;
					if(lpGroup->m_strGroupName.isEmpty()){
						lpGroup->m_strGroupName = tr("test %1").arg(itest);
					}
					foreach(XmlObject * config,group->children)
					{
						if(config->name == "item") { 
							pointId = config->attrib("objectid").toULongLong();
							strype = config->attrib("atype");
							sValue = config->attrib("value");
							ims = config->attrib("ms").toInt();
							sDesc = config->attrib("description");
							CIniPoint* pIniPoint = new CIniPoint;
							pIniPoint->m_Id = pointId;
							pIniPoint->m_strtype = strype;
							pIniPoint->m_Value = sValue;
							pIniPoint->m_ms = ims;
							pIniPoint->m_test = itest;
							pIniPoint->m_strDesc = sDesc;

							try{
								AType atType = pdatabase->matchAType(strype.toStdString().c_str());
								Data* pData = pdatabase->createData(atType);
								pdatabase->read(pointId,atType,pData);
								pIniPoint->m_strOrgValue = QString::fromUtf8(OMString(*pData).c_str());
							}
							catch( Exception & e ){
								std::cout<<"Exception when read org value, "<<e.getDescription()<<std::endl;
							}
							lpGroup->addPoint(pIniPoint);
						}
					}
					m_groupList->addGroup(lpGroup);
				}
			}
		}
		delete xmlObject;
    }
}
void CSimulator::saveXmlSetting(){
	char* env = getenv( "CPS_ENV" );
	QString strEnv( env );
	QString fileName( strEnv + "/etc/dmsimulator.xml" );
	QFile file(fileName);
	if(0 != file.open(QIODevice::ReadWrite|QIODevice::Truncate|QIODevice::Text))
	{
		QTextStream out(&file);
		out.setCodec("UTF-8");
		out << "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n";
		out << "<dmsimulator>\n";
		int nGroups = m_groupList->count();
		for( int i=0;i<nGroups;i++ ){
			CSimGroup* lpGroup = m_groupList->at(i);
				
			QString strText = lpGroup->m_strGroupName;
			out << "    <group name=\"" << strText <<"\"" << " description=\"\">\n";
			foreach(CIniPoint* pPoint,lpGroup->m_pointList ){
	
				out << "        <item atype=\"" << pPoint->m_strtype<<"\"" \
					<< " objectid=\"" <<pPoint->m_Id << "\"" \
					<< " value=\""<< pPoint->m_Value << "\""\
					<< " ms=\""<< pPoint->m_ms << "\""\
					<< " description=\"" << pPoint->m_strDesc << "\"/>\n";
			}
			out << "    </group>\n";
		}
		out << "</dmsimulator>\n";
		file.close();
		QMessageBox::information(this,tr("tips"),tr("save fault simulate configs sucessed."));
	}
	else{
		QMessageBox::warning(this,tr("warning"),tr("save fault simulate configs failed."));
	}
}
void CSimulator::onIniFaultConvertToXml(){

	Database* pdatabase = g_SApp->getDatabase();
	if( NULL == pdatabase ){
		return;
	}
	
	CSimGroupList groupList;

	char* env = getenv( "CPS_ENV" );
	QString strEnv( env );
	QString fileName( strEnv + "/etc/dmsimulator.ini" );

    QString fn = QFileDialog::getOpenFileName(this, tr("Open File..."),
                                              fileName, tr("ini file (*.ini);;All Files (*)"));
	if (fn.isEmpty()){
		return;
	}
	fileName = fn;

	const int wait_counts = 200;
	QProgressDialog progressDlg(this);	
	progressDlg.setWindowTitle(tr("Converting..."));
	progressDlg.setRange(1,wait_counts);
	progressDlg.setCancelButton(NULL);
	progressDlg.setWindowModality(Qt::WindowModal);
	progressDlg.setAutoClose(false);
	progressDlg.setAutoReset(false);

	QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));
	QSettings settings(fileName, QSettings::IniFormat);
	QList<CIniPoint*> list;
	QStringList strList0 = settings.childGroups();
	progressDlg.setRange(1,wait_counts + strList0.size());
	progressDlg.setValue(1);
	progressDlg.setVisible(true);
	foreach (QString strGroup, strList0 ) {
		settings.beginGroup( strGroup );
		progressDlg.setValue(progressDlg.value()+1);
		QStringList allkeys = settings.allKeys(); 
		if(!allkeys.contains("ObjectId") || !allkeys.contains("Atype")
			|| !allkeys.contains("ms")|| !allkeys.contains("test")){
			settings.endGroup();
			continue;  
		}
		ObId pointId = settings.value("ObjectId").toLongLong();  
		QString strype = settings.value("Atype").toString(); 
		QString sValue = settings.value("Value").toString(); 
		int ims = settings.value("ms").toInt(); 
		int itest = settings.value("test").toInt();   
		
		CIniPoint* pIniPoint = new CIniPoint;
		pIniPoint->m_Id = pointId;
		pIniPoint->m_strtype = strype;
		pIniPoint->m_Value = sValue;
		pIniPoint->m_ms = ims;
		pIniPoint->m_test = itest;
		strGroup = strGroup.trimmed();
		pIniPoint->m_strGroup = strGroup;
		
		try{
			AType atType = pdatabase->matchAType(strype.toStdString().c_str());
			Data* pData = pdatabase->createData(atType);
			pdatabase->read(pointId,atType,pData);
			pIniPoint->m_strOrgValue = QString::fromUtf8(OMString(*pData).c_str());
			delete pData;
		}
		catch( Exception & e ){
			std::cout<<"Exception when read or value, "<<e.getDescription()<<std::endl;
		}
		
		CSimGroup* group = groupList.addGroup(itest);
		if(group->m_strGroupName.isEmpty()){
			group->m_strGroupName = tr("test %1").arg(itest);
		}
		group->addPoint(pIniPoint);
		list << pIniPoint;

		settings.endGroup();
	}
	if(groupList.isEmpty()){
		QApplication::restoreOverrideCursor ();
		QMessageBox::warning(this,tr("warning"),tr("ini file is error!."));
		return;
	}
	//for load group item's description...
	QFile file_desc(fileName);
	file_desc.open(QFile::ReadOnly | QFile::Text);
	QTextStream in(&file_desc);
	QString strLast = "";

	while(!in.atEnd()){
		QString strLine = in.readLine();
		strLine = strLine.trimmed();
		if(strLine.startsWith("[")&& strLine.endsWith("]")){
			foreach(CIniPoint* pIniPoint,list){
				QString strGroup = pIniPoint->m_strGroup;
				strGroup = "["+strGroup+"]";
				if(strLine == strGroup){
					QString str = strLast.right(strLast.length() -1);
					str = str.trimmed();
					pIniPoint->m_strDesc = str;
						break;
				}
			}
		}
		strLast = strLine;
	}
	file_desc.close();



	for(int i = 0; i < wait_counts;i++){
		progressDlg.setValue(progressDlg.value()+1);
		ACE_OS::sleep(ACE_Time_Value(0,10*1000));
	}
	progressDlg.setVisible(false);

	fileName = fileName.left(fileName.lastIndexOf(".")) + QString(".xml"); 
	QString save_fn = QFileDialog::getSaveFileName(this, tr("Save File..."),
                                              fileName, tr("xml file (*.xml);;All Files (*)"));
	if (save_fn.isEmpty()){
		QApplication::restoreOverrideCursor ();
		return;
	}
	fileName = save_fn;

	QFile file_save(fileName);
	if(0 != file_save.open(QIODevice::ReadWrite|QIODevice::Truncate|QIODevice::Text))
	{
		QTextStream out(&file_save);
		out.setCodec("UTF-8");
		out << "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n";
		out << "<dmsimulator>\n";
		int nGroups = groupList.count();
		for( int i=0;i<nGroups;i++ ){
			CSimGroup* lpGroup = groupList.at(i);
				
			QString strText = lpGroup->m_strGroupName;
			out << "    <group name=\"" << strText <<"\"" << " description=\"\">\n";
			foreach(CIniPoint* pPoint,lpGroup->m_pointList ){
	
				out << "        <item atype=\"" << pPoint->m_strtype<<"\"" \
					<< " objectid=\"" <<pPoint->m_Id << "\"" \
					<< " value=\""<< pPoint->m_Value << "\""\
					<< " ms=\""<< pPoint->m_ms << "\""\
					<< " description=\"" << pPoint->m_strDesc << "\"/>\n";
			}
			out << "    </group>\n";
		}
		out << "</dmsimulator>\n";
		file_save.close();
		QApplication::restoreOverrideCursor ();
		QMessageBox::information(this,tr("tips"),tr("convert fault simulate configs sucessed."));
	}
	else{
		QApplication::restoreOverrideCursor ();
		QMessageBox::warning(this,tr("warning"),tr("convert fault simulate configs failed."));
	}
	QApplication::restoreOverrideCursor ();
	groupList.DeleteAll();
}

#include <QHBoxLayout>
void CSimulator::onSetData()
{
	/*QSplitter* m_pSplitter = new QSplitter(Qt::Horizontal);
	setCentralWidget(m_pSplitter);
	m_pSplitter->show();*/
	

	//QTableWidget* setDataWidget = new QTableWidget();
	////setDataWidget->setWindowTitle("Set Data");
	//setDataWidget->setColumnCount(4);
	//setDataWidget->setRowCount(100);
	//QStringList headerList;
	//headerList << "PointNumber" << "RemoteName" << "LinkName" << "CurrentValue";
	//setDataWidget->setHorizontalHeaderLabels(headerList);
	//int index = 1;
	//QTableWidgetItem* item = new QTableWidgetItem(QString::number(index));
	//setDataWidget->setItem(0, 0, item);
	
	//setDataWidget->show();
	

	dialog->show();
}

void CSimulator::onDataBlock()
{

}

void CSimulator::onTreeClicked(QTreeWidgetItem* witem)
{
	if (witem->parent() == NULL)
		return ;
	else
	{
		QTreeWidgetItem *tmp = witem->parent();
		
		ObId remote = (ObId)tmp->data(0, Qt::UserRole).toLongLong();
		int index = (tmp->indexOfChild(witem) + 1);
		foreach(PointTable* ptable, m_pPointTable)
		{
			if (ptable->remoteStation == remote)
			{
				m_currentRemote = remote;
				if(index == tmp->childCount() - 2)
				{
					setTableVisible(remote, 1);
					m_index = 1;
				}
				else if (index == tmp->childCount() - 3)
				{
					setTableVisible(remote, 0);
					m_index = 0;
				}
				else
					setTableVisible(remote, 2);
			}
		}
		
	}
}

void CSimulator::onTableCellChanged(int row, int col)
{
	Database* db = g_SApp->getDatabase();
	AType atDescription = db->matchAType("Description");
	AType atSOEState = db->matchAType("SOEState");
	AType atFieldState = db->matchAType("FieldState");
	AType atOriginalValue = db->matchAType("OriginalValue");
	foreach(PointTable* ptable, m_pPointTable)
	{
		if (ptable->remoteStation == m_currentRemote)
		{
			if (m_index == 0)//dps
			{
				bool ok;
				int block = (QString(ptable->dpstable->item(row, col)->text())).toInt(&ok, 10);
				int remoteIndex = ptable->dpstable->item(row, 0)->text().toInt(&ok, 10); 
				StringData str = "";
				if (block > 0)
					str = "1";
				foreach(PointInfo* info, pointinfo)
				{
					if (info->remoteStationId == m_currentRemote)
					{
				        foreach(RemoteDpsPoint* dps, info->dpslist)
						{
							if (dps->remoteIndex == remoteIndex)
							{
								ChoiceData soe,cos;
								try{
									db->write(dps->linkId, atDescription, &str);
									db->read(dps->linkId, atSOEState, &soe);
									db->read(dps->linkId, atFieldState, &cos);
									db->write(dps->linkId, atSOEState, &soe);
									db->write(dps->linkId, atFieldState, &cos);
								}catch(Exception &e){

								}
							}
						}
					}
				}
			}
			else if (m_index == 1) //mv
			{
				int block = ptable->mvtable->item(row, col)->text().toUInt();
				int remoteIndex = ptable->mvtable->item(row, 0)->text().toUInt(); 
				StringData str = "";
				if (block > 0)
					str = "1";
				foreach(PointInfo* info, pointinfo)
				{
					if (info->remoteStationId == m_currentRemote)
					{
						foreach(RemoteMvPoint* mv, info->mvlist)
						{
							if (mv->remoteIndex == remoteIndex)
							{
								FloatData fdata;
								try{
									db->write(mv->linkId, atDescription, &str);
									db->read(mv->linkId, atOriginalValue, &fdata);
									db->write(mv->linkId, atOriginalValue, &fdata);
								}catch(Exception &e){

								}
							}
						}
					}
				}
			}
		}
	}
}

void CSimulator::readRelaySetting()
{
	return readXmlRelaySetting();
/**
	Database* pdatabase = g_SApp->getDatabase();
	if( NULL == pdatabase ){
		return;
	}
	m_relayMap.clear();
	char* env = getenv( "CPS_ENV" );
	QString strEnv( env );
	QString fileName( strEnv + "/etc/dmrelays.ini" );
	QSettings settings(fileName, QSettings::IniFormat);
	settings.beginGroup( "RelaySettings" );
	int counts = settings.value("counts","0").toUInt();
	for(int i = 0; i < counts;i++){
		QString key = QString("ObjectId%1").arg(i+1);
		ObId id = settings.value(key).toLongLong();
		if(id != 0LL){
			try{
				OType otPoint = pdatabase->extractOType( id );
				if(otPoint != g_otLogicalDevice && otPoint != g_otIED && otPoint != g_otSubStation ){
					continue;
				}
				if(!m_relayMap.contains(id)){
					m_relayMap.insert(id,id);
				}
			}catch( Exception & e ){ 
				std::cout<<"Exception when extactOType, "<<e.getDescription()<<std::endl;
			}			
		}
	}
	settings.endGroup();
	/**/
}
void CSimulator::readXmlRelaySetting()
{
	Database* pdatabase = g_SApp->getDatabase();
	if( NULL == pdatabase ){
		return;
	}
	m_relayMap.clear();
	char* env = getenv( "CPS_ENV" );
	QString strEnv( env );
	QString fileName( strEnv + "/etc/dmrelays.xml" );

    XmlObject * xmlObject = SimConfHelper::loadXmlObject(fileName);
    if(xmlObject){
		if( xmlObject->name == "dmrelays") {
			int itest = 0; 
			foreach(XmlObject * config,xmlObject->children)
			{
				if(config->name == "relay") {
					ObId objId = config->attrib("objectid").toULongLong();
					if(objId != 0LL){
						try{
							OType otPoint = pdatabase->extractOType( objId );
							if(otPoint != g_otLogicalDevice && otPoint != g_otIED && otPoint != g_otSubStation ){
								continue;
							}
							StringData strName = "";
							pdatabase->read(objId,g_atName,&strName);//just for adjust obId's validable

							if(!m_relayMap.contains(objId)){
								m_relayMap.insert(objId,objId); 
							}
						}catch( Exception & e ){ 
							std::cout<<"readXmlRelaySetting Exception when read name, "<<e.getDescription()<<std::endl;
						}			
					}
				}
			}
		}
		delete xmlObject;
    }
}
void CSimulator::saveXmlRelaySetting(){
	char* env = getenv( "CPS_ENV" );
	QString strEnv( env );
	QString fileName( strEnv + "/etc/dmrelays.xml" );
	QFile file(fileName);
	if(0 != file.open(QIODevice::ReadWrite|QIODevice::Truncate|QIODevice::Text))
	{
		QTextStream out(&file);
		out.setCodec("UTF-8");
		out << "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n";
		out << "<!--only support LogicalDevice and IED/SubStation.-->";
		out << "<dmrelays>\n";
		foreach(ObId id,m_relayMap.values()){
			out << "    <relay objectid=\"" << id << "\" description=\"\"/>\n"; 
		}
		out << "</dmrelays>\n";
		file.close();
		QMessageBox::information(this,tr("tips"),tr("save simulate relay sets sucessed."));
	}
	else{
		QMessageBox::warning(this,tr("warning"),tr("save simulate relay sets failed."));
	}
}
CSimulator::CSimulator()
{
	//add by tcj
	generateXMLFile();
	m_helpWindow = NULL;
	m_xmlEditor = NULL;
	this->setAttribute(Qt::WA_QuitOnClose,true);
	m_bSimRelayEnabled = true;
	m_bPaused = false;
	
	intOTypeATypes(g_SApp->getDatabase());
	
	m_groupList = new CSimGroupList;

	readSetting();

	readRelaySetting();

	layoutUI();
	
	m_xmlEditor = new XmlFileEditor(this);

	refreshCurValue();
	
	registerChangeNotification();

	registerRelayNotification();
	
	m_cnt = 0;
	m_total = 0;
	m_timer = new QTimer;
	m_timer->setInterval( LOOP_TIMER_EPALSE );//10ms
	connect( m_timer,SIGNAL(timeout() ),this,SLOT( onTimeout() ) );

	m_ldCommStateTimer = new QTimer();
	m_ldCommStateTimer->setInterval( 10*1000 );//10s
	connect( m_ldCommStateTimer,SIGNAL(timeout() ),this,SLOT( onCheckLdCommState() ) );
	m_ldCommStateTimer->start();

	m_relayLinkedValueTimer = new QTimer();
	m_relayLinkedValueTimer->setInterval( 1000 );//1s
	connect( m_relayLinkedValueTimer,SIGNAL(timeout() ),this,SLOT( onUpdateRelayLinkedValue() ) );
	m_relayLinkedValueTimer->start();

	QTimer* delayWriteTimer = new QTimer();
	delayWriteTimer->setInterval( DELAY_TIMER_EPASE );//100 ms
	connect( delayWriteTimer,SIGNAL(timeout() ),this,SLOT( onWriteDelays() ) );
	delayWriteTimer->start();

	onCheckLdCommState();
}


CSimulator::~CSimulator()
{
	if( m_timer ){
		if( m_timer->isActive() ){
			m_timer->stop();
		}
		delete m_timer;
		m_timer = NULL;
	}
	if( m_ldCommStateTimer ){
		if( m_ldCommStateTimer->isActive() ){
			m_ldCommStateTimer->stop();
		}
		delete m_ldCommStateTimer;
		m_ldCommStateTimer = NULL;
	}
	if( m_relayLinkedValueTimer ){
		if( m_relayLinkedValueTimer->isActive() ){
			m_relayLinkedValueTimer->stop();
		}
		delete m_relayLinkedValueTimer;
		m_relayLinkedValueTimer = NULL;
	}
	m_groupList->DeleteAll();
	delete m_groupList;
	if(m_xmlEditor){
		delete m_xmlEditor;
		m_xmlEditor = NULL;
	}
	if(m_helpWindow){
		delete m_helpWindow;
		m_helpWindow = NULL;
	}
}

void CSimulator::GetRelayItems(RelayItem& rlyItem){
	Database* pdatabase = g_SApp->getDatabase();
	if( NULL == pdatabase ){
		return;
	}
	QList<ObId> list = m_relayMap.values();
	rlyItem.clear();
	foreach(ObId id,list){
		try{
			OType ot = pdatabase->extractOType(id);
			if(ot==g_otLogicalDevice){
				LinkData lnkData = 0LL;
				pdatabase->read(id,g_atParentLink,&lnkData);
				ObId iedId = (ObId)lnkData;
				pdatabase->read(iedId,g_atParentLink,&lnkData);
				ObId rootId = (ObId)lnkData;
				RelayItem* root = rlyItem.addItem(rootId);
				if(root){
					RelayItem* ied = root->addItem(iedId);
					if(ied){
						RelayItem* ld = ied->addItem(id);
						lnkData = id;
						Condition cond(g_atParentLink,EQ,&lnkData);
						//DPC
						int numbers_dpc = pdatabase->find(g_otDPCPoint,&cond,1);
						if(numbers_dpc > 0){
							RelayItem* group = ld->addItem((ObId)g_otDPCPoint);
							if(group){
								ObId* ids_dpc = new ObId[numbers_dpc + 10];
								pdatabase->find(g_otDPCPoint,&cond,1,ids_dpc,numbers_dpc);
								for(int i = 0;i <numbers_dpc;i++ ){
									group->addItem(ids_dpc[i]);
								}
								delete [] ids_dpc;
							}
						}
						
						//APC
						int numbers_apc = pdatabase->find(g_otAPCPoint,&cond,1);
						if(numbers_apc > 0){
							RelayItem* group = ld->addItem((ObId)g_otAPCPoint);
							if(group){
								ObId* ids_apc = new ObId[numbers_apc + 10];
								pdatabase->find(g_otAPCPoint,&cond,1,ids_apc,numbers_apc);
								for(int i = 0;i <numbers_apc;i++ ){
									group->addItem(ids_apc[i]);
								}
								delete [] ids_apc;
							}
						}

						//BSC
						int numbers_bsc = pdatabase->find(g_otBSCPoint,&cond,1);
						if(numbers_bsc > 0){
							RelayItem* group = ld->addItem((ObId)g_otBSCPoint);
							if(group){
								ObId* ids_bsc = new ObId[numbers_bsc + 10];
								pdatabase->find(g_otBSCPoint,&cond,1,ids_bsc,numbers_bsc);
								for(int i = 0;i <numbers_bsc;i++ ){
									group->addItem(ids_bsc[i]);
								}
								delete [] ids_bsc;
							}
						}
					}
				}
			}
			else if (ot==g_otIED || ot==g_otSubStation ){
				ObId iedId = id;
				LinkData lnkData = 0LL;
				pdatabase->read(iedId,g_atParentLink,&lnkData);
				ObId rootId = (ObId)lnkData;
				RelayItem* root = rlyItem.addItem(rootId);
				if(root){
					RelayItem* ied = root->addItem(iedId);
					if(ied){
						lnkData = iedId;
						Condition cond(g_atParentLink,EQ,&lnkData);
						int numbers = pdatabase->find(g_otLogicalDevice,&cond,1);
						ObId* ids = new ObId[numbers + 10];
						pdatabase->find(g_otLogicalDevice,&cond,1,ids,numbers);
						for(int i = 0;i <numbers;i++ ){
							LinkData lk = ids[i];
							Condition cond(g_atParentLink,EQ,&lk);
							RelayItem* ld = NULL;
							//DPC
							int numbers_dpc = pdatabase->find(g_otDPCPoint,&cond,1);
							if(numbers_dpc > 0){
								if(!ld) ld = ied->addItem(ids[i]);
								if(ld){
									RelayItem* group = ld->addItem((ObId)g_otDPCPoint);
									if(group){
										ObId* ids_dpc = new ObId[numbers_dpc + 10];
										pdatabase->find(g_otDPCPoint,&cond,1,ids_dpc,numbers_dpc);
										for(int j = 0;j <numbers_dpc;j++ ){
											group->addItem(ids_dpc[j]);
										}
										delete [] ids_dpc;
									}
								}
							}
							///APC
							int numbers_apc = pdatabase->find(g_otAPCPoint,&cond,1);
							if(numbers_apc > 0){
								if(!ld) ld = ied->addItem(ids[i]);
								if(ld){
									RelayItem* group = ld->addItem((ObId)g_otAPCPoint);
									if(group){
										ObId* ids_apc = new ObId[numbers_apc + 10];
										pdatabase->find(g_otAPCPoint,&cond,1,ids_apc,numbers_apc);
										for(int j = 0;j <numbers_apc;j++ ){
											group->addItem(ids_apc[j]);
										}
										delete [] ids_apc;
									}
								}
							}
							///BSC
							int numbers_bsc = pdatabase->find(g_otBSCPoint,&cond,1);
							if(numbers_apc > 0){
								if(!ld) ld = ied->addItem(ids[i]);
								if(ld){
									RelayItem* group = ld->addItem((ObId)g_otBSCPoint);
									if(group){
										ObId* ids_bsc = new ObId[numbers_bsc + 10];
										pdatabase->find(g_otBSCPoint,&cond,1,ids_bsc,numbers_bsc);
										for(int j = 0;j <numbers_bsc;j++ ){
											group->addItem(ids_bsc[j]);
										}
										delete [] ids_bsc;
									}
								}
							}
						}
						delete [] ids;
					}
				}
			}
		}
		catch(Exception& e){
			std::cout<<"layoutUI Exception::" << e.getDescription().c_str()<<std::endl;
		}
	}
}

QString CSimulator::GetIconString(ObId id){
	QString ret = "";
	Database* pdatabase = g_SApp->getDatabase();
	if(pdatabase && id != 0LL){
		OType ot = pdatabase->extractOType(id);
		return GetIconString(ot);
	}
	return ret;
}
QString CSimulator::GetIconString(OType otype){
	QString ret = "";
	Database* pdatabase = g_SApp->getDatabase();
	if(pdatabase && otype != 0){
		try{
			QString strPath = getenv( "CPS_ENV" );
			strPath += "/resource/";
			ret = strPath + QString(pdatabase->matchOName(otype)) + QString(".png");
		}
		catch(Exception& e){
			std::cout << "GetIconString Exception : "<<e.getDescription().c_str() << std::endl;
		}
	}
	return ret;
}

void CSimulator::InitRelayTree(RelayItem& rlyItem)
{
	if(!m_pRelayTree)
		return;
	Database* pdatabase = g_SApp->getDatabase();
	if( NULL == pdatabase ){
		return;
	}
	m_relayLinkedValueItem.clear();
	m_pRelayTree->clear();
	QTreeWidgetItem* baseItem = new QTreeWidgetItem(m_pRelayTree);
	baseItem->setText(0,tr("simulate relay group"));
	foreach(RelayItem* root ,rlyItem.list){
		QTreeWidgetItem* rootItem = new QTreeWidgetItem(baseItem);
		rootItem->setIcon(0,QIcon(GetIconString(root->itemId)));
		OMString strName = "123";
		g_SApp->ReadStringFromOMS(root->itemId,"Name",strName);
		rootItem->setText(0,QString::fromUtf8(strName.c_str()));
		rootItem->setData(0, QTreeWidgetItem::UserType, QVariant(root->itemId) );
		foreach(RelayItem* ied,root->list){
			QTreeWidgetItem* iedItem = new QTreeWidgetItem(rootItem);
			iedItem->setIcon(0,QIcon(GetIconString(ied->itemId)));
			
			OMString strName = "456";
			g_SApp->ReadStringFromOMS(ied->itemId,"Name",strName);
			iedItem->setText(0,QString::fromUtf8(strName.c_str()));
			iedItem->setData(0, QTreeWidgetItem::UserType, QVariant(ied->itemId) );		
			foreach(RelayItem* ld,ied->list){
				QTreeWidgetItem* ldItem = new QTreeWidgetItem(iedItem);
				ldItem->setIcon(0,QIcon(GetIconString(ld->itemId)));
				OMString strName = "";
				g_SApp->ReadStringFromOMS(ld->itemId,"Name",strName);
				ldItem->setText(0,QString::fromUtf8(strName.c_str()));
				ldItem->setData(0, QTreeWidgetItem::UserType, QVariant(ld->itemId) );

				foreach(RelayItem* group,ld->list){
					QTreeWidgetItem* groupItem = new QTreeWidgetItem(ldItem);
					OType ot = (OType)(group->itemId);
					QString groupName =  tr("unknown group");
					if(ot == g_otDPCPoint){
						groupName = tr("DPCPoint Group");
					}
					else if(ot == g_otAPCPoint){
						groupName = tr("APCPoint Group");
					}
					if(ot == g_otBSCPoint){
						groupName = tr("BSCPoint Group");
					}
					groupItem->setText(0,groupName);
					groupItem->setTextColor(0,Qt::darkGray);
					groupItem->setData(0, QTreeWidgetItem::UserType, QVariant(group->itemId) );	
					groupItem->setIcon(0,QIcon(GetIconString(ot)));

					foreach(RelayItem* dpc,group->list){
						ObId oid = dpc->itemId;
						QTreeWidgetItem* dpcItem = new QTreeWidgetItem(groupItem);
						dpcItem->setIcon(0,QIcon(GetIconString(dpc->itemId)));
						OMString strDPCName = "";
						OMString strDPSName = "";
						g_SApp->ReadStringFromOMS(oid,"Name",strDPCName);
						ObId dpsId = 0LL;
						OType ot = pdatabase->extractOType(oid);
						std::string strATpe = "";
						AType atValueType = 0;
						Data* pData = NULL;
						if(ot==g_otDPCPoint){
							strATpe = "DPSPointLink";
							atValueType = g_atFieldState;
							pData = pdatabase->createData(g_atFieldState);
						}
						else if(ot==g_otAPCPoint){
							strATpe = "MVPointLink";
							atValueType = g_atFieldValue;
							pData = pdatabase->createData(g_atFieldValue);
						}
						else if(ot==g_otBSCPoint){
							strATpe = "MVPointLink";
							atValueType = g_atFieldValue;
							pData = pdatabase->createData(g_atFieldValue);
						}
						g_SApp->ReadObIdFromOMS(oid,strATpe.c_str(),&dpsId);
						if(dpsId != 0LL && pData){
							g_SApp->ReadStringFromOMS(dpsId,"Name",strDPSName);
							dpcItem->setIcon(1,QIcon(GetIconString(dpsId)));
							dpcItem->setData(2, QTreeWidgetItem::UserType, QVariant(dpsId));
							m_relayLinkedValueItem << dpcItem;
							try{
								pdatabase->read(dpsId,atValueType,pData);
								dpcItem->setText(2,QString::fromUtf8(OMString(*pData).c_str()));
							}
							catch(...){
								if(pdatabase->extractOType(dpsId) == g_otINSPoint){
									try{
										IntegerData iv = 0;
										pdatabase->read(dpsId,g_atINSFieldState,&iv);
										dpcItem->setText(2,QString::fromUtf8(OMString(iv).c_str()));
									}
									catch(...){
									}
								}
							}
						}
						else{
							if(ot==g_otBSCPoint){
								dpcItem->setData(2, QTreeWidgetItem::UserType, QVariant(oid));
								m_relayLinkedValueItem << dpcItem;
								try{
									IntegerData iPos = 0;
									pdatabase->read(oid,atValueType,&iPos);
									dpcItem->setText(2,QString::number((int)iPos));
								}
								catch(...){
								}
							}
						}
						dpcItem->setText(0,QString::fromUtf8(strDPCName.c_str()));
						dpcItem->setText(1,QString::fromUtf8(strDPSName.c_str()));
						dpcItem->setData(0, QTreeWidgetItem::UserType, QVariant(oid) );
						if(pData){
							delete pData;
						}
					}
				}		
				ldItem->setExpanded(true);
			}
			iedItem->setExpanded(true);
		}
		rootItem->setExpanded(true);
	}
	baseItem->setExpanded(true);
//	m_pRelayTree->expandToDepth(2);
}

void CSimulator::onUpdateRelayLinkedValue(){
	Database* pdatabase = g_SApp->getDatabase();
	if( NULL == pdatabase ){
		return;
	}
	bool last_allExpand = true;
	QTreeWidgetItem* last_parent = NULL;
	foreach(QTreeWidgetItem* item,m_relayLinkedValueItem)
	{
		bool allExpand = true;
		QTreeWidgetItem* parent = item->parent();
		if(last_parent==parent){
			allExpand = last_allExpand;
		}
		else{
			last_parent = parent;
			while( parent ){
				if(!parent->isExpanded()){
					allExpand = false;
					break;
				}
				parent = parent->parent();
			}
			last_allExpand = allExpand;
		}
		if(!allExpand){
			continue;
		}
		ObId id = item->data(2,QTreeWidgetItem::UserType).toULongLong();
		if(id > 0LL){
			Data* pData = NULL;
			try{
				OType ot = pdatabase->extractOType(id);
				AType atValueType = 0;
				if(ot==g_otDPSPoint){
					atValueType = g_atFieldState;
					pData = pdatabase->createData(atValueType);
				}
				else if(ot==g_otMVPoint){
					atValueType = g_atFieldValue;
					pData = pdatabase->createData(atValueType);
				}
				else if(ot==g_otBSCPoint){
					atValueType = g_atPosValue;
					pData = pdatabase->createData(atValueType);
				}
				else if(ot ==g_otINSPoint){
					atValueType = g_atINSFieldState;
					pData = pdatabase->createData(atValueType);
				}
				else{
					continue;
				}
				pdatabase->read(id,atValueType,pData);
				item->setText(2,QString::fromUtf8(OMString(*pData).c_str()));
			}
			catch(...){
			}
			if(pData){
				delete pData;
			}
		}
	}
}
void CSimulator::onWriteDelays(){
	int size = m_delayWrites.size();
	for(int i= size-1;i >= 0;i--){
		DelayWriteData* delayData = m_delayWrites.at(i);
		if(delayData->write()){
			m_delayWrites.removeAt(i);
			delete delayData;
		}
	}
}
void CSimulator::InitFaultTree(){
	if(!pTree)
		return;
	Database* pDatabase = g_SApp->getDatabase();
	if( NULL == pDatabase ){
		return;
	}
	pTree->clear();
	QTreeWidgetItem* rootItem = new QTreeWidgetItem( pTree );
	rootItem->setText(0,tr("dmsimulator group"));
	for(int i = 0; i < m_groupList->size();i++ ){
		CSimGroup* group = m_groupList->at(i);
		QTreeWidgetItem* pTypeItem = new QTreeWidgetItem( rootItem );
		pTypeItem->setText( 0,QString("[%1]_").arg(i) + group->m_strGroupName );
		pTypeItem->setData( 0, QTreeWidgetItem::UserType, QVariant(group->m_nGroupId) );
		pTypeItem->setFlags( Qt::ItemIsUserCheckable | Qt::ItemIsEnabled );
//		pTypeItem->setCheckState( 0,Qt::Checked );
		pTypeItem->setCheckState( 0,Qt::Unchecked );
		foreach(CIniPoint* pPoint,group->m_pointList){
			QTreeWidgetItem* pChildItem = new QTreeWidgetItem( pTypeItem );
			pChildItem->setData( 0, QTreeWidgetItem::UserType, QVariant((qulonglong)pPoint) );
		
			QString  textName;
			OMString strName;
			try{
				StringData str_Name;
				pDatabase->read( pPoint->m_Id,g_atName,&str_Name);
				strName = (OMString)str_Name;

				//g_SApp->ReadStringFromOMS( pPoint->m_Id,"Name",strName );
				ObId objectId = pPoint->m_Id;
				for(int i = 0; i < 2;i++){
					ObId parentId = 0LL;
					g_SApp->ReadObIdFromOMS( objectId,"ParentLink",&parentId );
					if(parentId != 0LL){
						OMString strName1 = "";
						g_SApp->ReadStringFromOMS( parentId,"Name",strName1 );
						objectId = parentId;
						if(strName1 != "")
							strName = strName1 + OMString("->") + strName;
					}
				}
			}catch( Exception & e ){
				std::cout<<"exception when read name"<<e.getDescription()<<std::endl;
				pChildItem->setBackgroundColor(0,Qt::red);
			}
			textName = QString::fromUtf8( strName.c_str() );
			
			pChildItem->setText( 0,textName );
			pChildItem->setText( 1,pPoint->m_strtype );
			try{
				OType ot = pDatabase->extractOType(pPoint->m_Id);
				const ObjectType* objType = pDatabase->getObjectType(ot);
				if(objType){
					if(NULL==objType->getObjectAttribute(pPoint->m_strtype.toStdString())){
						pChildItem->setBackgroundColor(1,Qt::red);
					}
				}
			}
			catch(Exception & e){
				pChildItem->setBackgroundColor(1,Qt::red);
			}

			QString str;
			pChildItem->setText( 2,(pPoint->m_Value) );
			pChildItem->setText( 3,QString( "0" ) );			
		}
	}
	for( int i=0;i<4;i++ ){
		pTree->resizeColumnToContents( i );	
	}
	pTree->setColumnWidth( 0,260 );
	pTree->setColumnWidth( 1,80 );
	pTree->setColumnWidth( 2,80 );
	pTree->setColumnWidth( 3,80 );
	
	pTree->setAlternatingRowColors( true );
	setAutoFillBackground(true);
//	pTree->expandAll();
}
void CSimulator::CancelFaultNotify(){
	Database* pDatabase = g_SApp->getDatabase();
	if( NULL == pDatabase ){
		return;
	}
	for(int i = 0; i < m_groupList->size();i++ ){
		CSimGroup* group = m_groupList->at(i);
		Request req;
		foreach(CIniPoint* pIniPoint,group->m_pointList ){
			try{
				pDatabase->cancelNotification((void*)(pIniPoint));
			}
			catch( Exception & e ){
				std::cout<<"exception when CancelFaultNotify, "<<e.getDescription()<<std::endl;
			}
		}
	}
}
void CSimulator::layoutUI()
{
	setWindowTitle( tr("dmsimulator") );

	createMenuToolbar();

	

	pTree = new TreeWidget;
	QStringList titleList;
	titleList << tr("Name") << tr("Attribute") << tr("TargetValue") << tr("CurValue");
	pTree->setColumnCount( 4 );
	pTree->setHeaderLabels( titleList );
	InitFaultTree();
	connect(pTree,SIGNAL(rightClicked(QTreeWidgetItem* ,const QPoint& )),this,SLOT(onFaultRightClicked(QTreeWidgetItem* ,const QPoint& )));
	
	m_pRelayTree = new TreeWidget;
	QStringList title;
	title << tr("Name") << tr("Linked Point Name") << tr("Value");
	m_pRelayTree->setColumnCount( 3 );
	m_pRelayTree->setHeaderLabels( title );
	m_pRelayTree->setColumnWidth( 0,260 );
	m_pRelayTree->setColumnWidth( 1,200 );
	m_pRelayTree->setColumnWidth( 2,120 );
	m_pRelayTree->setAlternatingRowColors( true );

	RelayItem rlyItem;
	GetRelayItems(rlyItem);
	InitRelayTree(rlyItem);
	rlyItem.clear();
	connect(m_pRelayTree,SIGNAL(rightClicked(QTreeWidgetItem* ,const QPoint& )),this,SLOT(onRelayRightClicked(QTreeWidgetItem* ,const QPoint& )));

	m_logWidget = new LogTableWidget;
	connect(m_logWidget,SIGNAL(RightMouseClicked(QTableWidgetItem* ,const QPoint& )),this,SLOT(onTableMenu(QTableWidgetItem* ,const QPoint& )));
	
	pTreeMainWnd = new QMainWindow;
	pTreeMainWnd->setCentralWidget(pTree);

	pRelayMainWnd = new QMainWindow;
	pRelayMainWnd->setCentralWidget(m_pRelayTree);

	QToolBar* ptoolbar = pTreeMainWnd->addToolBar( tr("Fault ToolBar") );
	m_faultToolBar = ptoolbar;
	ptoolbar->setAllowedAreas( Qt::AllToolBarAreas );
	ptoolbar->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
	ptoolbar->addAction( actStart );
	ptoolbar->addAction( actPause );
	ptoolbar->addAction( actStop );
	ptoolbar->addSeparator();
	ptoolbar->addAction( actReset );
	ptoolbar->addAction( actRefresh );
	QPushButton* btn = NULL;
	btn = (QPushButton*)(ptoolbar->widgetForAction(actStop));
	btn->setEnabled(false);
	btn = (QPushButton*)(ptoolbar->widgetForAction(actPause));
	btn->setEnabled(false);	
	m_faultToolBar->toggleViewAction()->setEnabled(false);
	//////////////////////////////////////////
	QToolBar* pRelayBar = pRelayMainWnd->addToolBar( tr("Relay ToolBar") );
	m_relayToolBar = pRelayBar;
	pRelayBar->setAllowedAreas( Qt::AllToolBarAreas );
	pRelayBar->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
	pRelayBar->addAction( actEnableSimRelay );
	btn = (QPushButton*)(pRelayBar->widgetForAction(actEnableSimRelay));
	btn->setDown(m_bSimRelayEnabled);
	m_relayToolBar->toggleViewAction()->setEnabled(false);

	m_pCycleWindow = new CycleFaultWindow(this);
//	m_pCycleWindow->hide();

	QSplitter* split = new QSplitter(Qt::Vertical,this);

	QSplitter* split1 = new QSplitter(split);
	QSplitter* split2 = new QSplitter(Qt::Vertical,split1);

	pTreeMainWnd->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
	pRelayMainWnd->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);

	split2->addWidget(pTreeMainWnd);
	split2->addWidget(m_pCycleWindow);
	split2->setStretchFactor(0, 5);
	split2->setStretchFactor(1, 2);

//	split1->addWidget(pTreeMainWnd);
	split1->addWidget(pRelayMainWnd);
	split1->setStretchFactor(0, 3);
	split1->setStretchFactor(1, 2);

	split->addWidget(m_logWidget);
	split->setStretchFactor(0, 3);
	split->setStretchFactor(1, 2);
/**
	if(m_relayMap.isEmpty()){
		m_logWidget->hide();
		pRelayMainWnd->hide();
	}
/**/
	setCentralWidget( split );
	resize( 900,700 );
}
void CSimulator::TraceLogInfo(QString strLogInfo,ObId id,int type,QString expValue){
	if(m_logWidget){
	
		QDateTime dt = QDateTime::currentDateTime();
		QString strTime = dt.toString("yyyy-MM-dd hh:mm:ss.zzz");
		QString strIED="",strLD="",strDPCPoint="",strDPSPoint="";
		Database* pdatabase = g_SApp->getDatabase();
		if( NULL != pdatabase && id != 0LL){
			try{
				OType ot = pdatabase->extractOType(id);
				if(ot == g_otLogicalDevice){
					try{
						StringData strName;
						pdatabase->read(id,g_atName,&strName);
						strLD = QString::fromUtf8(((std::string)strName).c_str());
						LinkData lnkData = 0LL;
						pdatabase->read(id,g_atParentLink,&lnkData);
						ObId objId = (ObId)lnkData;
						if(objId != 0LL){
							pdatabase->read(objId,g_atName,&strName);
							strIED = QString::fromUtf8(((std::string)strName).c_str());
						}
					}
					catch(...){
					}
				}
				else if(ot == g_otIED){
					try{
						StringData strName;
						pdatabase->read(id,g_atName,&strName);
						strIED = QString::fromUtf8(((std::string)strName).c_str());
					}
					catch(...){
					}
				}
				else
				{
					ObId objId = id;
					LinkData lnkData = 0LL;
					if(ot == g_otDPCPoint){
						pdatabase->read(id,g_atDPSPointLink,&lnkData);
					}
					else if(ot == g_otAPCPoint){
						pdatabase->read(id,g_atMVPointLink,&lnkData);
					}
					ObId dpsId = (ObId)lnkData;
					if(dpsId != 0LL){
						StringData strName;
						pdatabase->read(dpsId,g_atName,&strName);
						strDPSPoint = QString::fromUtf8(((std::string)strName).c_str());
					}
					for(int i = 0; i < 3;i++){
						lnkData = 0LL;
						StringData strName;
						pdatabase->read(objId,g_atName,&strName);
						pdatabase->read(objId,g_atParentLink,&lnkData);
						objId = (ObId)lnkData;
						if( i==2){
							strIED = QString::fromUtf8(((std::string)strName).c_str());
							break;
						}
						else if( i == 1){
							strLD = QString::fromUtf8(((std::string)strName).c_str());
						}
						else if(i == 0 ){
							strDPCPoint = QString::fromUtf8(((std::string)strName).c_str());
						}
					}
				}
			}
			catch(Exception& e){
				std::cout<<"exception when call function TraceLogInfo ::"<<e.getDescription().c_str()<<std::endl;
			}
		}

		m_logWidget->AddItem(strTime,strLogInfo,strIED,strLD,strDPCPoint,strDPSPoint,expValue,type); 
	}
}
void CSimulator::onRelayRightClicked(QTreeWidgetItem * item, const QPoint& point){
	if(item==m_pRelayTree->topLevelItem(0)){
		QMenu menu;
		menu.addAction(actReloadRelays);
		menu.addSeparator();
		menu.addAction(actEditRelayXml);
		menu.exec(point);
	}
}
void CSimulator::onFaultRightClicked(QTreeWidgetItem * item, const QPoint& point){
	if(item==pTree->topLevelItem(0)){
		QMenu menu;
		menu.addAction(actReloadFault);
		menu.addSeparator();
		menu.addAction(actEditFaultXml);
		menu.exec(point);
	}
}
void CSimulator::refreshCurValue(){

	QTreeWidgetItem* rootItem = pTree->topLevelItem(0);
	int itopcnt = rootItem->childCount();
	for( int i=0;i<itopcnt;i++ ){
		QTreeWidgetItem* ptopItem = rootItem->child( i );

		int childcnt = ptopItem->childCount();
		for( int j=0;j<childcnt;j++ ){
			QTreeWidgetItem* pchildItem = ptopItem->child( j );
			//pchildItem->setBackgroundColor( 0,QColor(Qt::red) );

			Data* pData = NULL;
			try{
				Database* pDatabase = g_SApp->getDatabase();
				if( NULL == pDatabase ){
					continue;
				}
				CIniPoint* point = (CIniPoint*)(pchildItem->data( 0,QTreeWidgetItem::UserType ).toULongLong());
				ObId id = point->m_Id;
				QString strTyep = point->m_strtype;

				AType atType = 0;
				try{
					atType = pDatabase->matchAType( strTyep.toLocal8Bit().data() );
				}
				catch(...){
					continue;
				}
				try{
					pData = pDatabase->createData(atType);
					pDatabase->read( id, atType, pData);
				}
				catch(...){
					if(pData) delete pData;
					continue;
				}

			}catch( Exception & e ){
				std::cout<<"exception when read point value, "<<e.getDescription()<<std::endl;
				if(pData) delete pData;
				continue;
			}
			OMString strData = OMString(*pData);
			if(pData->getDBDataType() == DB_CHOICE_DATA){
				strData = 	QString("%1").arg((int)(*((IntegerData*)pData))).toStdString();
			}
			QString str = QString::fromUtf8(strData.c_str());
			pchildItem->setText(3,str );
			if(pData) delete pData;
		}
	}
}		

//注意阻塞时不会及时刷新界面
QTreeWidgetItem* CSimulator::getRowBylpPointer( qulonglong lpPointer){
	QTreeWidgetItem* itemRet = NULL;
	QTreeWidgetItem* rootItem = pTree->topLevelItem(0);
	int itopcnt = rootItem->childCount();
	for( int i=0;i<itopcnt;i++ ){
		QTreeWidgetItem* ptopItem = rootItem->child( i );

		int childcnt = ptopItem->childCount();
		for( int j=0;j<childcnt;j++ ){
			QTreeWidgetItem* pchildItem = ptopItem->child( j );
			qulonglong itemPointer = pchildItem->data( 0,QTreeWidgetItem::UserType ).toLongLong();
			if( lpPointer == itemPointer ){
				itemRet = pchildItem;
				break;
			}
		}
	}
	return itemRet;
}

void CSimulator::clearBackGroundColor()
{
	QTreeWidgetItem* rootItem = pTree->topLevelItem(0);
	int itopcnt = rootItem->childCount();
	for( int i=0;i<itopcnt;i++ ){
		QTreeWidgetItem* ptopItem = rootItem->child( i );
		QBrush topcolor = ptopItem->background( 1 );

		int childcnt = ptopItem->childCount();
		for( int j=0;j<childcnt;j++ ){
			QTreeWidgetItem* pchildItem = ptopItem->child( j );
			pchildItem->setBackground( 3,topcolor/*tpalette.brush(QPalette::AlternateBase)*/ );

		}

	}

}

void CSimulator::startSimulator()
{
	Database* pDatabase = g_SApp->getDatabase();
	if( NULL == pDatabase ){
		return;
	}
	int icnt = m_taskPointList.count();
	if( icnt > 0 ){
		CIniPoint* pIniPoint = m_taskPointList.at( 0 );
		m_cnt = 0;
		m_total = pIniPoint->m_ms / LOOP_TIMER_EPALSE;
		if( m_total <= 1 ){
			m_total = 1;
		}
		((QPushButton*)(m_faultToolBar->widgetForAction(actStart)))->setEnabled(false);
		actStart->setEnabled(false);
		((QPushButton*)(m_faultToolBar->widgetForAction(actStop)))->setEnabled(true);
		actStop->setEnabled(true);
		((QPushButton*)(m_faultToolBar->widgetForAction(actPause)))->setEnabled(true);
		actPause->setEnabled(true);
		m_bPaused = true;
		onPause();
		m_timer->start();
	}
}
void CSimulator::stopSimulator(){
	m_bPaused = true;
	onPause();
	m_timer->stop();
	m_taskPointList.clear();
	pTree->setCurrentItem( 0 );
	((QPushButton*)(m_faultToolBar->widgetForAction(actStart)))->setEnabled(true);
	((QPushButton*)(m_faultToolBar->widgetForAction(actStop)))->setEnabled(false);
	((QPushButton*)(m_faultToolBar->widgetForAction(actPause)))->setEnabled(false);
	actStart->setEnabled(true);
	actStop->setEnabled(false);
	actPause->setEnabled(false);
}

bool CSimulator::checkSelected(PointList& list)
{
	list.clear();

	QTreeWidgetItem* rootItem = pTree->topLevelItem(0);
	int itopcnt = rootItem->childCount();
	for( int i=0;i<itopcnt;i++ ){
		QTreeWidgetItem* pTopItem = rootItem->child( i );
		if( NULL == pTopItem ){
			continue;
		}
		if( Qt::Checked == pTopItem->checkState( 0 ) ){
			int iTest = pTopItem->data( 0,QTreeWidgetItem::UserType ).toInt();
			list << m_groupList->GetGroupPoints(iTest);
		}
	}
	
	if( 0 == list.count() ){
		QMessageBox::warning(this, tr("dmsimulator"),
			tr("No test selected.\n"
			"Please select 1 test at least."),
			QMessageBox::Close );
		return false;
	}
	return true;
}

void CSimulator::onStart()
{	
	if( !checkSelected(m_taskPointList) ){
		return;
	}
	
	QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));

	clearBackGroundColor();

	startSimulator();

	QApplication::restoreOverrideCursor ();

}
void CSimulator::onStop()
{
	stopSimulator();
}
void CSimulator::onPause()
{
	m_bPaused = !m_bPaused;
	QPushButton* btn = ((QPushButton*)(m_faultToolBar->widgetForAction(actPause)));

	btn->setIcon(QIcon(m_bPaused?":/images/resume.png":":/images/pause.png"));
	btn->setText(m_bPaused?tr("resume"):tr("pause"));
	actPause->setText(btn->text());
	actPause->setIcon(btn->icon());
}

void CSimulator::onReset()
{
	PointList list;
	if( !checkSelected(list) ){
		return;
	}
	
	QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));

	clearBackGroundColor();

	resetSimulator(list);
	
//	ACE_OS::sleep( 1 );//1s
	refreshCurValue();
	
	QApplication::restoreOverrideCursor ();

}


void CSimulator::onRefresh()
{
	QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));
	refreshCurValue();
	QApplication::restoreOverrideCursor ();
}

void CSimulator::resetSimulator(PointList& list)
{
	Database* pDatabase = g_SApp->getDatabase();
	if( NULL == pDatabase ){
		return;
	}

	if(list.size() > 0){
		int ipos = 0;//reqs pos index
		Request* reqs = new Request[ list.size()*2 + 10 ];
		try{
			foreach( CIniPoint* pIniPoint,list ){
				AType atType = 0;
				try{
					atType = pDatabase->matchAType( pIniPoint->m_strtype.toLocal8Bit().data() );
				}
				catch(...){
					continue;
				}
				Data* pData = NULL;
				try{
					pData = pDatabase->createData(atType);
					reqs[ipos].set( pIniPoint->m_Id, atType, pData );
					ipos++;
				}
				catch(...){
					if(pData) delete pData;
				}
				if(pIniPoint->m_strtype == "FieldState"){
					IntegerData* iData = NULL;
					try{
						iData = new IntegerData(0);
						reqs[ipos].set( pIniPoint->m_Id, g_atSOEState, iData,0,0,PUT_IF_NOT_EQUAL );
						ipos++;
					}
					catch(...){
						if(iData) delete iData;
					}
				}
			}
			if(ipos > 0){
				pDatabase->write( reqs, ipos ); 
			}
		}
		catch( Exception & e ){
			std::cout<<"exception when write reset, "<<e.getDescription()<<std::endl;
		}
		for(int i = 0; i< ipos;i++){
			delete reqs[i].getData();
		}
		delete [] reqs;
	}
}

void CSimulator::closeEvent ( QCloseEvent * event )
{
	if(QMessageBox::question( this,tr("info"),tr("are you show to quit?"),QMessageBox::Yes|QMessageBox::No ) == QMessageBox::No){
		event->ignore();
		return;
	}
	if(m_xmlEditor){
		m_xmlEditor->hide();
		delete m_xmlEditor;
		m_xmlEditor = NULL;
	}
	if(m_helpWindow){
		m_helpWindow->close();
		delete m_helpWindow;
		m_helpWindow = NULL;
	}
}

void CSimulator::registerChangeNotification()
{
	Database* pDatabase = g_SApp->getDatabase();
	if( NULL == pDatabase ){
		return;
	}
	
	for(int i = 0; i < m_groupList->size();i++ ){
		CSimGroup* group = m_groupList->at(i);
		Request req;
		foreach(CIniPoint* pIniPoint,group->m_pointList ){
			try{
				AType atType = pDatabase->matchAType( pIniPoint->m_strtype.toUtf8().data() );
				req.set( pIniPoint->m_Id, atType, 0, NEW_NOTIFICATION, PointStateChangeCallback, (void*)(pIniPoint), NOTIFY_ON_CHANGE );
				pDatabase->notify( &req, 1 );
			}
			catch( Exception & e ){
				std::cout<<"exception when register notify, "<<e.getDescription()<<std::endl;
			}
		}
	}
}
void CSimulator::registerRelayNotification()
{
	Database* pDatabase = g_SApp->getDatabase();
	if( NULL == pDatabase ){
		return;
	}
	
	Request req;
	req.setObId(0);
	try{
		/////////////relay////////////////
		req.set( g_atDPCSelect,g_otDPCPoint , NEW_NOTIFICATION, ControlPointCallback, (void*)(this), NOTIFY_ON_WRITE );
		pDatabase->notify( &req, 1 ); 
		req.set( g_atDPCOperate,g_otDPCPoint , NEW_NOTIFICATION, ControlPointCallback, (void*)(this), NOTIFY_ON_WRITE );
		pDatabase->notify( &req, 1 );
		req.set( g_atDPCCancel,g_otDPCPoint , NEW_NOTIFICATION, ControlPointCallback, (void*)(this), NOTIFY_ON_WRITE );
		pDatabase->notify( &req, 1 );
		/////////////setpoint/////////////
		req.set( g_atAPCFloatSelect,g_otAPCPoint , NEW_NOTIFICATION, ControlPointCallback, (void*)(this), NOTIFY_ON_WRITE );
		pDatabase->notify( &req, 1 ); 
		req.set( g_atAPCFloatOperate,g_otAPCPoint , NEW_NOTIFICATION, ControlPointCallback, (void*)(this), NOTIFY_ON_WRITE );
		pDatabase->notify( &req, 1 );
		req.set( g_atAPCFloatCancel,g_otAPCPoint , NEW_NOTIFICATION, ControlPointCallback, (void*)(this), NOTIFY_ON_WRITE );
		pDatabase->notify( &req, 1 );
		/////////////tapchange////////////
		req.set( g_atBSCSelect,g_otBSCPoint , NEW_NOTIFICATION, ControlPointCallback, (void*)(this), NOTIFY_ON_WRITE );
		pDatabase->notify( &req, 1 ); 
		req.set( g_atBSCOperate,g_otBSCPoint , NEW_NOTIFICATION, ControlPointCallback, (void*)(this), NOTIFY_ON_WRITE );
		pDatabase->notify( &req, 1 );
		req.set( g_atBSCCancel,g_otBSCPoint , NEW_NOTIFICATION, ControlPointCallback, (void*)(this), NOTIFY_ON_WRITE );
		pDatabase->notify( &req, 1 );

		//////////protmanager////////////////
		Request reqs[2];
		reqs[0].set( g_atDevManagementTrigger,g_otLogicalDevice , NEW_NOTIFICATION, ControlPointCallback, (void*)(this), NOTIFY_ON_WRITE );
		reqs[1].set( g_atRequestId,g_otLogicalDevice , OMSCONTEXT, ControlPointCallback, (void*)(this), NOTIFY_ON_WRITE );
		pDatabase->notify( reqs, 2 );	
	
		//////////SPGPoint////////////////
		req.set( g_atSPGSelect,g_otSPGPoint , NEW_NOTIFICATION, ControlPointCallback, (void*)(this), NOTIFY_ON_WRITE );
		pDatabase->notify( &req, 1 ); 
		req.set( g_atSPGOperate,g_otSPGPoint , NEW_NOTIFICATION, ControlPointCallback, (void*)(this), NOTIFY_ON_WRITE );
		pDatabase->notify( &req, 1 );
		req.set( g_atSPGCancel,g_otSPGPoint , NEW_NOTIFICATION, ControlPointCallback, (void*)(this), NOTIFY_ON_WRITE );
		pDatabase->notify( &req, 1 );
	}
	catch( Exception & e ){
		std::cout<<"exception when register notify, "<<e.getDescription()<<std::endl;
	}	
}
void CSimulator::rowPointChange( ObId id, const Notification* notif,void* clientdata )
{
	CIniPoint* lpPoint = (CIniPoint*)clientdata;
	QTreeWidgetItem* item = this->getRowBylpPointer((qulonglong)lpPoint);
	if(item){
		const Data* data = notif->getData();
		OMString strData = OMString(*data);
		if(data->getDBDataType() == DB_CHOICE_DATA){
			strData = 	QString("%1").arg((int)(*((IntegerData*)data))).toStdString();
		}
		QString strText = QString::fromUtf8(strData.c_str());
		if(strText != item->text(3)){
			item->setBackgroundColor( 3,Qt::red );	
		}
		item->setText(3, strText);
	}
}
bool CSimulator::IsSimulatorControl(ObId id){
	if(m_relayMap.isEmpty())
		return false;

	Database* pDatabase = g_SApp->getDatabase();
	if( NULL == pDatabase ){
		return false;
	}
	try{
		ObId objId = id;
		while(1){
			LinkData lnkData;
			pDatabase->read(objId,g_atParentLink,&lnkData);
			objId = (ObId)lnkData;
			if(objId != 0){
				OType ot = pDatabase->extractOType(objId);
				if(ot==g_otLogicalDevice){
					if(m_relayMap.contains(objId))
						return true;
				}
				else if(ot==g_otIED){
					if(m_relayMap.contains(objId))
						return true;
					else 
						return false;
				}
				else if(ot==g_otSubStation){
					if(m_relayMap.contains(objId))
						return true;
					else 
						return false;
				}
			}
			else{
				break;
			}
		}
	}
	catch(Exception& e){
		std::cout << "IsSimulatorControl Exception: "<<e.getDescription().c_str() << std::endl;
		this->TraceLogInfo(QString("IsSimulatorControl Exception:%1").arg(e.getDescription().c_str()));
	}
	return false;
}
void CSimulator::DoControl( ObId id, const Notification* notif )
{
	if(!m_bSimRelayEnabled)
		return;

	Database* pDatabase = g_SApp->getDatabase();
	if( NULL == pDatabase ){
		return;
	}
	if(id == 0LL)
		return;
	OType otRet = pDatabase->extractOType(id);
	if(otRet == g_otDPCPoint ){
		DoRelay(id,notif);
	}
	else if( otRet == g_otAPCPoint){
		DoSetPoint(id,notif);
	}
	else if( otRet == g_otBSCPoint){
		DoTapChange(id,notif);
	}
	else  if( otRet == g_otLogicalDevice){
		DoProtManager(id,notif);
	}
	else if(otRet == g_otSPGPoint){
		DoSPGPointRelay(id,notif);
	}
}
void CSimulator::DoRelay( ObId id, const Notification* notif )
{
	if(!m_bSimRelayEnabled)
		return;
	Database* pDatabase = g_SApp->getDatabase();
	if( NULL == pDatabase ){
		return;
	}
	if(id == 0LL)
		return;
	OType otRet = pDatabase->extractOType(id);
	if(otRet != g_otDPCPoint ){
		return;
	}
	int iExecuteState = 0;
	if(IsSimulatorControl(id)){	
		AType atTrigger = notif->getAType();
		if(atTrigger == g_atDPCSelect){
			g_SApp->WriteIntToOMS(id,"ControlResult",CONTROL_SELECT_SUCC);
			this->TraceLogInfo(tr("Control select sucessed."),id,INFO_TYPE_SUCC);
		}
		else if(atTrigger == g_atDPCOperate){
			const IntegerData* data =  (IntegerData*) (notif->getData());
			int result = (int)(*data);
			Data* pdata = 0;
			QString expValue = "";
			try{
				LinkData lnkData;
				pDatabase->read(id,g_atDPSPointLink,&lnkData);
				if(lnkData != 0LL){ 
					IntegerData relayValue(0);
					pDatabase->read(id,g_atExpectValue,&relayValue);
					pDatabase->write((ObId)lnkData,g_atFieldState,&relayValue);
					//ACE_OS::sleep(ACE_Time_Value(0,(ACE_OS::rand()%994 + 5))*1000);
					//pDatabase->write((ObId)lnkData,g_atSOEState,&relayValue,PUT_IF_NOT_EQUAL);
					int delay = ACE_OS::rand()%994 + 5;
					m_delayWrites<<new DelayWriteData(pDatabase,(ObId)lnkData,g_atSOEState,relayValue.clone(),PUT_IF_NOT_EQUAL,delay);

					pdata = pDatabase->createData(g_atFieldState);
					pDatabase->read((ObId)lnkData,g_atFieldState,pdata);
					ChoiceData* chValue = (ChoiceData*)(pdata);
					expValue = QString::fromUtf8(chValue->getStrings()[relayValue].c_str()); 
					//expValue = QString::fromUtf8(OMString(*pdata).c_str());
				}
				else{
					pdata = pDatabase->createData(atTrigger);
					pDatabase->read(id,atTrigger,pdata);
					expValue = QString::fromUtf8(OMString(*pdata).c_str());
				}
			}
			catch(Exception& e){
				std::cout << "DoRelay Exception: "<<e.getDescription() << std::endl;
				g_SApp->WriteIntToOMS(id,"ControlResult",CONTROL_OPERATE_FAIL);
				g_SApp->WriteIntToOMS(id,"ExecuteState",iExecuteState);
				this->TraceLogInfo(tr("Control operate failed."),id,INFO_TYPE_FAIL,expValue);
				if(pdata) delete pdata;
				return;
			}
			g_SApp->WriteIntToOMS(id,"ControlResult",CONTROL_OPERATE_SUCC);
			g_SApp->WriteIntToOMS(id,"ExecuteState",iExecuteState);
			this->TraceLogInfo(tr("Control operate sucessed."),id,INFO_TYPE_SUCC,expValue);
			if(pdata) delete pdata;
		}
		else if(atTrigger == g_atDPCCancel){
			g_SApp->WriteIntToOMS(id,"ControlResult",CONTROL_CANCEL_SUCC);
			g_SApp->WriteIntToOMS(id,"ExecuteState",iExecuteState);
			this->TraceLogInfo(tr("Control cancel sucessed."),id,INFO_TYPE_SUCC);
		}
	}
} 
void CSimulator::DoSPGPointRelay( ObId id, const Notification* notif )
{
	if(!m_bSimRelayEnabled)
		return;
	Database* pDatabase = g_SApp->getDatabase();
	if( NULL == pDatabase ){
		return;
	}
	if(id == 0LL)
		return;
	OType otRet = pDatabase->extractOType(id);
	if(otRet != g_otSPGPoint ){
		return;
	}
	if(IsSimulatorControl(id)){	
		AType atTrigger = notif->getAType();
		if(atTrigger == g_atSPGSelect){
			g_SApp->WriteIntToOMS(id,"ControlResult",CONTROL_SELECT_SUCC);
			this->TraceLogInfo(tr("SPGPoint select sucessed."),id,INFO_TYPE_SUCC);
		}
		else if(atTrigger == g_atSPGOperate){
			const IntegerData* data =  (IntegerData*) (notif->getData());
			int result = (int)(*data);
			QString expValue = "";
			try{
				AType atDownLoadBoolValue = pDatabase->matchAType("DownLoadBoolValue");
				AType atActualBoolValue = pDatabase->matchAType("ActualBoolValue");		
				IntegerData iValue(result);
				//pDatabase->read(id,atDownLoadBoolValue,&iValue);//SPG not used DownLoadBoolValue!!!
				//pDatabase->write(id,atActualBoolValue,&iValue,PUT_IF_NOT_EQUAL);
				m_delayWrites<<new DelayWriteData(pDatabase,id,atActualBoolValue,iValue.clone(),PUT_IF_NOT_EQUAL);

				ChoiceData chData;
				pDatabase->read(id,atDownLoadBoolValue,&chData);
				expValue = QString::fromUtf8(OMString(chData).c_str());
			}
			catch(Exception& e){
				std::cout << "DoSPGPointRelay Exception: "<<e.getDescription() << std::endl;
				g_SApp->WriteIntToOMS(id,"ControlResult",CONTROL_OPERATE_FAIL);
				this->TraceLogInfo(tr("SPGPoint operate failed."),id,INFO_TYPE_FAIL,expValue);
				return;
			}
			g_SApp->WriteIntToOMS(id,"ControlResult",CONTROL_OPERATE_SUCC);
			this->TraceLogInfo(tr("SPGPoint operate sucessed."),id,INFO_TYPE_SUCC,expValue);
		}
		else if(atTrigger == g_atSPGCancel){
			g_SApp->WriteIntToOMS(id,"ControlResult",CONTROL_CANCEL_SUCC);
			this->TraceLogInfo(tr("SPGPoint cancel sucessed."),id,INFO_TYPE_SUCC);
		}
	}
}

void CSimulator::DoSetPoint( ObId id, const Notification* notif )
{
	if(!m_bSimRelayEnabled)
		return;
	Database* pDatabase = g_SApp->getDatabase();
	if( NULL == pDatabase ){
		return;
	}
	if(id == 0LL)
		return;
	OType otRet = pDatabase->extractOType(id);
	if(otRet != g_otAPCPoint ){
		return;
	}
	int iExecuteState = 0;
	if(IsSimulatorControl(id)){	
		AType atTrigger = notif->getAType();
		if(atTrigger == g_atAPCFloatSelect||atTrigger == g_atAPCIntSelect){
			g_SApp->WriteIntToOMS(id,"ControlResult",CONTROL_SELECT_SUCC);
			this->TraceLogInfo(tr("SetPoint select sucessed."),id,INFO_TYPE_SUCC);
		}
		else if(atTrigger == g_atAPCFloatOperate){
			const IntegerData* data =  (IntegerData*) (notif->getData());
			int result = (int)(*data);
			QString expValue = "";
			try{
				LinkData lnkData;
				pDatabase->read(id,g_atMVPointLink,&lnkData);
				if(lnkData != 0LL){
					FloatData fValue = 0.0f;
					pDatabase->read(id,g_atAPCExpectValue,&fValue);
					pDatabase->write((ObId)lnkData,g_atFieldValue,&fValue);
					expValue = QString::fromUtf8(OMString(fValue).c_str());
				}
				else{
					FloatData fValue = 0.0f;
					pDatabase->read(id,g_atAPCExpectValue,&fValue);
					expValue = QString::fromUtf8(OMString(fValue).c_str());
				}
			}
			catch(Exception& e){
				std::cout << "DoSetPoint Exception: "<<e.getDescription() << std::endl;
				g_SApp->WriteIntToOMS(id,"ControlResult",CONTROL_OPERATE_FAIL);
				g_SApp->WriteIntToOMS(id,"ExecuteState",iExecuteState);
				this->TraceLogInfo(tr("SetPoint operate failed."),id,INFO_TYPE_FAIL,expValue);
				return;
			}
			g_SApp->WriteIntToOMS(id,"ControlResult",CONTROL_OPERATE_SUCC);
			g_SApp->WriteIntToOMS(id,"ExecuteState",iExecuteState);
			this->TraceLogInfo(tr("SetPoint operate sucessed."),id,INFO_TYPE_SUCC,expValue);
		}
		else if(atTrigger == g_atAPCIntOperate){
			const IntegerData* data =  (IntegerData*) (notif->getData());
			int result = (int)(*data);
			QString expValue = "";
			try{
				LinkData lnkData;
				pDatabase->read(id,g_atMVPointLink,&lnkData);
				if(lnkData != 0LL){
					FloatData fValue = 0.0f;
					pDatabase->read(id,g_atAPCExpectValue,&fValue);
					expValue = QString::fromUtf8(OMString(fValue).c_str());
					try{
						pDatabase->write((ObId)lnkData,g_atFieldValue,&fValue);
					}
					catch(...){
						IntegerData iData = (int)((double)fValue);
						pDatabase->write((ObId)lnkData,g_atINSFieldState,&iData);
						expValue = QString::fromUtf8(OMString(iData).c_str());
					}
				}
				else{
					FloatData fValue = 0.0f;
					pDatabase->read(id,g_atAPCExpectValue,&fValue);
					expValue = QString::fromUtf8(OMString(fValue).c_str());
				}
			}
			catch(Exception& e){
				std::cout << "DoSetPoint Exception: "<<e.getDescription() << std::endl;
				g_SApp->WriteIntToOMS(id,"ControlResult",CONTROL_OPERATE_FAIL);
				g_SApp->WriteIntToOMS(id,"ExecuteState",iExecuteState);
				this->TraceLogInfo(tr("SetPoint operate failed."),id,INFO_TYPE_FAIL,expValue);
				return;
			}
			g_SApp->WriteIntToOMS(id,"ControlResult",CONTROL_OPERATE_SUCC);
			g_SApp->WriteIntToOMS(id,"ExecuteState",iExecuteState);
			this->TraceLogInfo(tr("SetPoint operate sucessed."),id,INFO_TYPE_SUCC,expValue);
		}
		else if(atTrigger == g_atAPCFloatCancel || atTrigger == g_atAPCIntCancel){
			g_SApp->WriteIntToOMS(id,"ControlResult",CONTROL_CANCEL_SUCC);
			g_SApp->WriteIntToOMS(id,"ExecuteState",iExecuteState);
			this->TraceLogInfo(tr("SetPoint cancel sucessed."),id,INFO_TYPE_SUCC);
		}
	}
} 
void CSimulator::DoTapChange( ObId id, const Notification* notif )
{
	if(!m_bSimRelayEnabled)
		return;
	Database* pDatabase = g_SApp->getDatabase();
	if( NULL == pDatabase ){
		return;
	}
	if(id == 0LL)
		return;
	OType otRet = pDatabase->extractOType(id);
	if(otRet != g_otBSCPoint ){
		return;
	}
	int iExecuteState = 0;
	if(IsSimulatorControl(id)){	
		AType atTrigger = notif->getAType();
		const IntegerData* data =  (IntegerData*) (notif->getData());
		int result = (int)(*data);
		QString expValue = "";
		if(atTrigger == g_atBSCSelect){
			g_SApp->WriteIntToOMS(id,"ControlResult",CONTROL_SELECT_SUCC);
			this->TraceLogInfo(tr("TapChange select sucessed."),id,INFO_TYPE_SUCC);
		}
		else if(atTrigger == g_atBSCOperate){
			try{
				IntegerData iData = 0;
				pDatabase->read(id,g_atExpectPosValue,&iData);
				pDatabase->write(id,g_atPosValue,&iData);
				expValue = QString::fromUtf8(OMString(iData).c_str());

				LinkData lnkData;
				pDatabase->read(id,g_atMVPointLink,&lnkData);
				if(lnkData != 0LL){
					FloatData fValue = (double)((int)iData);
					pDatabase->write((ObId)lnkData,g_atFieldValue,&fValue);
				}
			}
			catch(Exception& e){
				std::cout << "TapChange Exception: "<<e.getDescription() << std::endl;
				if(result==0){
					g_SApp->WriteIntToOMS(id,"ControlResult",CONTROL_BSC_STOP_FAIL);
					this->TraceLogInfo(tr("TapChange stop failed."),id,INFO_TYPE_FAIL,expValue);
				}
				else if(result==1 || result==2){
					g_SApp->WriteIntToOMS(id,"ControlResult",CONTROL_BSC_OPER_FAIL);
					if(result==1)
						this->TraceLogInfo(tr("TapChange down failed."),id,INFO_TYPE_FAIL,expValue);
					else
						this->TraceLogInfo(tr("TapChange up failed."),id,INFO_TYPE_FAIL,expValue);
				}
				g_SApp->WriteIntToOMS(id,"ExecuteState",iExecuteState);
				return;
			}
			if(result==0){
				g_SApp->WriteIntToOMS(id,"ControlResult",CONTROL_BSC_STOP_SUCC);
				this->TraceLogInfo(tr("TapChange stop sucessed."),id,INFO_TYPE_SUCC,expValue);
			}
			else if(result==1 || result==2){
				g_SApp->WriteIntToOMS(id,"ControlResult",CONTROL_BSC_OPER_SUCC);
				if(result==1)
					this->TraceLogInfo(tr("TapChange down sucessed."),id,INFO_TYPE_SUCC,expValue);
				else
					this->TraceLogInfo(tr("TapChange up sucessed."),id,INFO_TYPE_SUCC,expValue);
			}
			g_SApp->WriteIntToOMS(id,"ExecuteState",iExecuteState);
		}
		else if(atTrigger == g_atBSCCancel){
			g_SApp->WriteIntToOMS(id,"ControlResult",CONTROL_CANCEL_SUCC);
			g_SApp->WriteIntToOMS(id,"ExecuteState",iExecuteState);
			this->TraceLogInfo(tr("TapChange cancel sucessed."),id,INFO_TYPE_SUCC);
		}
	}
}

void CSimulator::DoProtManager( ObId id, const Notification* notif )
{
	if(!m_bSimRelayEnabled)
		return;
	Database* pDatabase = g_SApp->getDatabase();
	if( NULL == pDatabase ){
		return;
	}
	if(id == 0LL)
		return;
	OType otRet = pDatabase->extractOType(id);
	if(otRet != g_otLogicalDevice ){
		return;
	}
	if(IsSimulatorControl(id)){	
		int numbers = notif->getNumberOfDataItems();
		if(numbers != 2){
			std::cout<<"DoProtManager, but notif->getNumberOfDataItems() != 2"<<std::endl;
			return;
		}
		const Request* reqs = notif->getDataItems();
		const IntegerData* triggerData= static_cast<const IntegerData*>(reqs[0].getData()); 
		const IntegerData* rqsIdData= static_cast<const IntegerData*>(reqs[1].getData());	
		g_SApp->WriteIntToOMS(id,"RequestId",0);
		int responeId = rqsIdData->operator int();
		AType atTrigger = notif->getAType();
		const IntegerData* data =  (IntegerData*) (notif->getData());
		int result = (int)(*data);
		QString expValue = "";
		/////the number's means see cps model.xls
		if(result <= 3 || (result >= 5 && result <= 7) ||  (result >= 9 && result <= 11) || result == 14){
			g_SApp->WriteIntToOMS(id,"ResponseId",responeId);
			g_SApp->WriteIntToOMS(id,"DevManagementResult",TRIGGER_RESULT_SUCC);
			this->TraceLogInfo(tr("%1 Sucessed.").arg(GetStringByTriggerValue(result)),id,INFO_TYPE_SUCC);
		}
		else if(result == 4){//ack download value
			if(doDownloadValue(id)){
				g_SApp->WriteIntToOMS(id,"ResponseId",responeId);
				g_SApp->WriteIntToOMS(id,"DevManagementResult",TRIGGER_RESULT_SUCC);
				this->TraceLogInfo(tr("%1 Sucessed.").arg(GetStringByTriggerValue(result)),id,INFO_TYPE_SUCC);
			}
			else{
				g_SApp->WriteIntToOMS(id,"ResponseId",responeId);
				g_SApp->WriteIntToOMS(id,"DevManagementResult",TRIGGER_RESULT_FAIL);
				this->TraceLogInfo(tr("%1 Failed.").arg(GetStringByTriggerValue(result)),id,INFO_TYPE_FAIL);			
			}
		}
		else if(result == 8){//ack download area
			try{
				int area = 0;
				g_SApp->ReadIntFromOMS(id,"RunArea",&area);
				//g_SApp->WriteIntToOMS(id,"CurrentArea",area);
				AType atCurrentArea = pDatabase->matchAType("CurrentArea");
				IntegerData iData = area;
				m_delayWrites<<new DelayWriteData(pDatabase,id,atCurrentArea,iData.clone(),PUT_IF_NOT_EQUAL);
				expValue = QString::number(area);
			}
			catch(...){
				g_SApp->WriteIntToOMS(id,"ResponseId",responeId);
				g_SApp->WriteIntToOMS(id,"DevManagementResult",TRIGGER_RESULT_FAIL);
				this->TraceLogInfo(tr("%1 Failed.").arg(GetStringByTriggerValue(result)),id,INFO_TYPE_FAIL,expValue);
				return;
			}
			g_SApp->WriteIntToOMS(id,"ResponseId",responeId);
			g_SApp->WriteIntToOMS(id,"DevManagementResult",TRIGGER_RESULT_SUCC);
			this->TraceLogInfo(tr("%1 Sucessed.").arg(GetStringByTriggerValue(result)),id,INFO_TYPE_SUCC,expValue);			
		}
		else if(result == 12||result == 15){//call fault list
			int nTriggerSuccValue = TRIGGER_RESULT_SUCC;
			int nTriggerFailValue = TRIGGER_RESULT_FAIL;
			if(result == 15){
				 nTriggerSuccValue = TRIGGER_RESULT_FILE_SUCC;
				nTriggerFailValue = TRIGGER_RESULT_FILE_FAIL;
			}
			m_faultTime = OMSTime(OMSTime::CURRENT); 
			m_faultTime.set(m_faultTime.getSeconds(),(m_faultTime.getNanoseconds()/(100*1000)) * (100*1000));

			QString strList;
			strList.sprintf("%d,%s\n",ACE_OS::rand()%9998 + 1,m_faultTime.convertToString().c_str());
			QString listName = "../data/accident/wavefilelist.txt";
			QFile file(listName);
			if(0==file.open(QIODevice::ReadWrite|QIODevice::Truncate|QIODevice::Text)){
				g_SApp->WriteIntToOMS(id,"ResponseId",responeId);
				g_SApp->WriteIntToOMS(id,"DevManagementResult",nTriggerFailValue);
				this->TraceLogInfo(tr("%1 Failed.").arg(GetStringByTriggerValue(result)),id,INFO_TYPE_FAIL);
				return;
			}
			QTextStream out( &file );
			out << strList;
			out.flush();
			file.close();
			QString writeName = "../accident/wavefilelist.txt"; 
			g_SApp->WriteFileToOMS(id,"ListFile",writeName.toUtf8().constData());
			g_SApp->WriteIntToOMS(id,"ResponseId",responeId);
			g_SApp->WriteIntToOMS(id,"DevManagementResult",nTriggerSuccValue);
			this->TraceLogInfo(tr("%1 Sucessed.").arg(GetStringByTriggerValue(result)),id,INFO_TYPE_SUCC);
		}
		else if(result == 13 || result == 16){//call fault file
			doCallFaultFile(id,result,responeId);		
		}
		else{	
			g_SApp->WriteIntToOMS(id,"ResponseId",responeId);
			g_SApp->WriteIntToOMS(id,"DevManagementResult",TRIGGER_RESULT_SUCC);
			this->TraceLogInfo(tr("%1 Sucessed.").arg(GetStringByTriggerValue(result)),id,INFO_TYPE_SUCC);
		}
	}
}
bool CSimulator::doCallFaultFile(ObId id,int nTrigger,int responseId){
	Database* pdatabase = g_SApp->getDatabase();
	if( NULL == pdatabase ){
		return false;
	}
	if(id == 0LL)
		return false;

	int nTriggerSuccValue = TRIGGER_RESULT_SUCC;
	int nTriggerFailValue = TRIGGER_RESULT_FAIL;
	int result = nTrigger;
	if(result != 13 && result != 16){
		return false;
	}

	if(result == 16){
		nTriggerSuccValue = TRIGGER_RESULT_FILE_SUCC;
		nTriggerFailValue = TRIGGER_RESULT_FILE_FAIL;
	}
	char szTime[256] = "";
	OMSTime time = m_faultTime;
	int year,month,day,hour,minute,second,msecond;
	time.getDateTimeFields(&year,&month,&day,&hour,&minute,&second,&msecond);
	msecond /= 100;
	msecond *= 100;
	ACE_OS::sprintf(szTime, "%04d-%02d-%02d-%02d-%02d-%02d-%06d", year,month,day,hour,minute,second,msecond);
	ObId idIED = 0LL;
	g_SApp->ReadObIdFromOMS(id,"ParentLink",&idIED);

	OMString strIEDName = "";
	g_SApp->ReadStringFromOMS(idIED,"Name",strIEDName);
	OMString strLDName = "";
	g_SApp->ReadStringFromOMS(id,"Name",strLDName);
	OMString strCPU = "";
	g_SApp->ReadStringFromOMS(id,"Cpuid",strCPU);

	OMString strEquipmentName = strIEDName+ strLDName;
	OMString strFileName = strEquipmentName + OMString("_");
	if(ACE_OS::strlen(strCPU.c_str()) > 0)
		strFileName += (OMString(strCPU)+OMString("_"));

	OMString strSaveLocalFile = OMString("../data/accident/") + strFileName + OMString(szTime);
	OMString strSaveDBFile = OMString("../accident/") + strFileName + OMString(szTime);

	QFile sim_file_hdr(":/fault/sim_fault.hdr");
	if(0==sim_file_hdr.open(QIODevice::ReadOnly)){
		g_SApp->WriteIntToOMS(id,"ResponseId",responseId);
		g_SApp->WriteIntToOMS(id,"DevManagementResult",nTriggerFailValue);
		this->TraceLogInfo(tr("%1 Failed.").arg(GetStringByTriggerValue(result)),id,INFO_TYPE_FAIL);
		return false;			
	}
	int size = sim_file_hdr.size();
	char* pBuffer = new char[size + 10];
	ACE_OS::memset(pBuffer,0,size+10);
	sim_file_hdr.read(pBuffer,size);
	sim_file_hdr.close();
	std::string strHdr = pBuffer;
	delete [] pBuffer;
	pBuffer = NULL;

	QFile hdrFile(QString::fromUtf8(strSaveLocalFile.c_str()) + QString(".hdr"));
	if(0==hdrFile.open(QIODevice::ReadWrite|QIODevice::Truncate)){
		g_SApp->WriteIntToOMS(id,"ResponseId",responseId);
		g_SApp->WriteIntToOMS(id,"DevManagementResult",nTriggerFailValue);
		this->TraceLogInfo(tr("%1 Failed.").arg(GetStringByTriggerValue(result)),id,INFO_TYPE_FAIL);
		return false;
	}
	try{
		ObId iedId = 0LL;
		g_SApp->ReadObIdFromOMS(id,"ParentLink",&iedId);
		if(iedId != 0LL){
			OMString iedName = "";
			g_SApp->ReadStringFromOMS(iedId,"Name",iedName);
			std::string::size_type pos = std::string::npos;
			std::string key = "PSL600U_PS6000+";
			pos = strHdr.find(key);
			if(pos != std::string::npos){
				//strHdr.replace(pos,key.length(),iedName.c_str(),iedName.length());
			}	
			LinkData lnkData = iedId;
			Condition cond(g_atParentLink,EQ,&lnkData);
			ObId ids[2];
			OType otAccessPoint = pdatabase->matchOType("AccessPoint");
			OType otFeAcp = pdatabase->matchOType("FeAcp");
			OType findOt = otFeAcp;
			if(pdatabase->extractOType(iedId)==g_otIED){
				findOt = otAccessPoint;
			}
			else{
				findOt = otFeAcp;
			}
			int number = pdatabase->find(findOt,&cond,1,ids,2);
			OMString strAddress = "";
			if(number == 1){
				g_SApp->ReadStringFromOMS(ids[0],"Address",strAddress);
				key = "172.20.20.234";
				pos = strHdr.find(key);
				if(pos != std::string::npos){
					strHdr.replace(pos,key.length(),strAddress.c_str(),strAddress.length());
				}				
			}
			else if(number == 2){
				g_SApp->ReadStringFromOMS(ids[0],"Address",strAddress);
				key = "172.20.20.234";
				pos = strHdr.find(key);
				if(pos != std::string::npos){
					strHdr.replace(pos,key.length(),strAddress.c_str(),strAddress.length());
				}	
				key = "172.30.20.234";
				g_SApp->ReadStringFromOMS(ids[1],"Address",strAddress);
				pos = strHdr.find(key);
				if(pos != std::string::npos){
					strHdr.replace(pos,key.length(),strAddress.c_str(),strAddress.length());
				}	
			}
		}
	}
	catch(...){
	}
	QString strTime_hdr;
	strTime_hdr.sprintf("%04d-%02d-%02d %02d:%02d:%02d:%03d",year,month,day,hour,minute,second,msecond/1000);
	QString strTime_rpt;
	strTime_rpt = strTime_hdr;

	std::string key = "2014-03-15 12:46:19:700";
	std::string::size_type pos = strHdr.find(key);
	if(pos != std::string::npos){
		std::string val = strTime_hdr.toStdString();
		strHdr.replace(pos,key.length(),val.c_str(),val.length());
	}
	hdrFile.write(strHdr.c_str(),strHdr.length());
	hdrFile.close();

	QFile sim_file_cfg(":/fault/sim_fault.cfg");
	if(0==sim_file_cfg.open(QIODevice::ReadOnly)){
		g_SApp->WriteIntToOMS(id,"ResponseId",responseId);
		g_SApp->WriteIntToOMS(id,"DevManagementResult",nTriggerFailValue);
		this->TraceLogInfo(tr("%1 Failed.").arg(GetStringByTriggerValue(result)),id,INFO_TYPE_FAIL);
		return false;			
	}
	size = sim_file_cfg.size();
	pBuffer = new char[size + 10];
	ACE_OS::memset(pBuffer,0,size+10);
	sim_file_cfg.read(pBuffer,size);
	sim_file_cfg.close();
	std::string strCfg = pBuffer;
	delete [] pBuffer;
	pBuffer = NULL;

	QFile cfgFile(QString::fromUtf8(strSaveLocalFile.c_str()) + QString(".cfg"));
	if(0==cfgFile.open(QIODevice::ReadWrite|QIODevice::Truncate)){
		g_SApp->WriteIntToOMS(id,"ResponseId",responseId);
		g_SApp->WriteIntToOMS(id,"DevManagementResult",nTriggerFailValue);
		this->TraceLogInfo(tr("%1 Failed.").arg(GetStringByTriggerValue(result)),id,INFO_TYPE_FAIL);
		return false;
	}
			
	QString strTime_cfg1;
	QString strTime_cfg2;
	strTime_cfg1.sprintf("%04d/%02d/%02d,%02d:%02d:%02d.%06d",year,month,day,hour,minute,second,msecond);
	time_t tms = time.getSeconds();
	const int iFaultSpan = 77500;
	if(msecond >= iFaultSpan)
		msecond -= iFaultSpan;
	else{
		tms -= 1;
		msecond = 1000*1000 - (iFaultSpan-msecond);
	}
	OMSTime time2(tms,msecond*1000);
	time2.getDateTimeFields(&year,&month,&day,&hour,&minute,&second,&msecond);
	msecond /= 100;
	msecond *= 100;
	strTime_cfg2.sprintf("%04d/%02d/%02d,%02d:%02d:%02d.%06d",year,month,day,hour,minute,second,msecond);

	key = "03/15/14,12:46:19.700051";
		pos = strCfg.find(key);
	if(pos != std::string::npos){
		std::string val = strTime_cfg1.toStdString();
		strCfg.replace(pos,key.length(),val.c_str(),val.length());
	}
	key = "03/15/14,12:46:19.622551";
	pos = strCfg.find(key);
	if(pos != std::string::npos){
		std::string val = strTime_cfg2.toStdString();
		strCfg.replace(pos,key.length(),val.c_str(),val.length());
	}
	cfgFile.write(strCfg.c_str(),strCfg.length());
	cfgFile.close();


	QFile sim_file_dat(":/fault/sim_fault.dat");
	if(0==sim_file_dat.open(QIODevice::ReadOnly)){
		g_SApp->WriteIntToOMS(id,"ResponseId",responseId);
		g_SApp->WriteIntToOMS(id,"DevManagementResult",nTriggerFailValue);
		this->TraceLogInfo(tr("%1 Failed.").arg(GetStringByTriggerValue(result)),id,INFO_TYPE_FAIL);
		return false;
	}
	size = sim_file_dat.size();
	pBuffer = new char[size + 10];
	ACE_OS::memset(pBuffer,0,size+10);
	sim_file_dat.read(pBuffer,size);
	sim_file_dat.close();
	QFile datFile(QString::fromUtf8(strSaveLocalFile.c_str()) + QString(".dat"));
	if(0==datFile.open(QIODevice::ReadWrite|QIODevice::Truncate)){
		g_SApp->WriteIntToOMS(id,"ResponseId",responseId);
		g_SApp->WriteIntToOMS(id,"DevManagementResult",nTriggerFailValue);
		this->TraceLogInfo(tr("%1 Failed.").arg(GetStringByTriggerValue(result)),id,INFO_TYPE_FAIL);
		delete [] pBuffer;
		return false;
	}
	datFile.write(pBuffer,size);
	datFile.close();
	delete [] pBuffer;
	pBuffer = NULL;

///////////////////////////////////////////////////////////////////////////////////////////////////////////
	QFile sim_file_rpt(":/fault/sim_fault.html");
	if(0==sim_file_rpt.open(QIODevice::ReadOnly)){
		g_SApp->WriteIntToOMS(id,"ResponseId",responseId);
		g_SApp->WriteIntToOMS(id,"DevManagementResult",nTriggerFailValue);
		this->TraceLogInfo(tr("%1 Failed.").arg(GetStringByTriggerValue(result)),id,INFO_TYPE_FAIL);
		return false;			
	}
	size = sim_file_rpt.size();
	pBuffer = new char[size + 10];
	ACE_OS::memset(pBuffer,0,size+10);
	sim_file_rpt.read(pBuffer,size);
	sim_file_rpt.close();
	std::string strrpt = pBuffer;
	delete [] pBuffer;
	pBuffer = NULL;

	key = "2014-03-15 12:46:19:700";
	pos = strrpt.find(key);
	if(pos != std::string::npos){
		std::string val = strTime_rpt.toStdString();
		strrpt.replace(pos,key.length(),val.c_str(),val.length());
	}
	try{
		ObId iedId = 0LL;
		g_SApp->ReadObIdFromOMS(id,"ParentLink",&iedId);
		if(iedId != 0LL){
			OMString iedName = "";
			g_SApp->ReadStringFromOMS(iedId,"Name",iedName);
			std::string::size_type pos = std::string::npos;
			std::string key = "PSL600U_PS6000+";
			pos = strrpt.find(key);
			if(pos != std::string::npos){
				strrpt.replace(pos,key.length(),iedName.c_str(),iedName.length());
			}	
			LinkData lnkData = iedId;
			Condition cond(g_atParentLink,EQ,&lnkData);
			ObId ids[2];
			OType otAccessPoint = pdatabase->matchOType("AccessPoint");
			OType otFeAcp = pdatabase->matchOType("FeAcp");
			OType findOt = otFeAcp;
			if(pdatabase->extractOType(iedId)==g_otIED){
				findOt = otAccessPoint;
			}
			else{
				findOt = otFeAcp;
			}
			int number = pdatabase->find(findOt,&cond,1,ids,2);
			OMString strAddress = "";
			if(number == 1){
				g_SApp->ReadStringFromOMS(ids[0],"Address",strAddress);
				key = "172.20.20.234";
				pos = strrpt.find(key);
				if(pos != std::string::npos){
					//strrpt.replace(pos,key.length(),strAddress.c_str(),strAddress.length());
				}				
			}
			else if(number == 2){
				g_SApp->ReadStringFromOMS(ids[0],"Address",strAddress);
				key = "172.20.20.234";
				pos = strrpt.find(key);
				if(pos != std::string::npos){
					strrpt.replace(pos,key.length(),strAddress.c_str(),strAddress.length());
				}	
				key = "172.30.20.234";
				g_SApp->ReadStringFromOMS(ids[1],"Address",strAddress);
				pos = strrpt.find(key);
				if(pos != std::string::npos){
					strrpt.replace(pos,key.length(),strAddress.c_str(),strAddress.length());
				}	
			}
		}
	}
	catch(...){
	}
	QFile rptFile(QString::fromUtf8(strSaveLocalFile.c_str()) + QString(".html"));
	if(0==rptFile.open(QIODevice::ReadWrite|QIODevice::Truncate)){
		g_SApp->WriteIntToOMS(id,"ResponseId",responseId);
		g_SApp->WriteIntToOMS(id,"DevManagementResult",nTriggerFailValue);
		this->TraceLogInfo(tr("%1 Failed.").arg(GetStringByTriggerValue(result)),id,INFO_TYPE_FAIL);
		return false;
	}
	rptFile.write(strrpt.c_str(),strrpt.length());
	rptFile.close();

	doFaultSimpleReport(id,strSaveDBFile + OMString(".html"));

///////////////////////////////////////////////////////////////////////////////////////////////////////////

	g_SApp->WriteFileToOMS(id,"HdrFile",strSaveDBFile + OMString(".hdr"));
	g_SApp->WriteFileToOMS(id,"CfgFile",strSaveDBFile + OMString(".cfg"));
	g_SApp->WriteFileToOMS(id,"DatFile",strSaveDBFile + OMString(".dat"));

	g_SApp->WriteIntToOMS(id,"ResponseId",responseId);
	g_SApp->WriteIntToOMS(id,"DevManagementResult",nTriggerSuccValue);
	this->TraceLogInfo(tr("%1 Sucessed.").arg(GetStringByTriggerValue(result)),id,INFO_TYPE_SUCC);
	return true;
}
bool CSimulator::doFaultSimpleReport(ObId id,OMString fileName){
	Database* pdatabase = g_SApp->getDatabase();
	if( NULL == pdatabase ){
		return false;
	}
	if(id == 0LL)
		return false;
	try{
		LinkData lnkData = 0LL;
		pdatabase->read(id,g_atParentLink,&lnkData);//IED
		if(lnkData != 0LL){
			Condition cond(g_atParentLink,EQ,&lnkData);
			ObId rpt_id = 0LL;
			OType otRDRE = pdatabase->matchOType("RDRE");
			int numbers = pdatabase->find(otRDRE,&cond,1,&rpt_id,1);
			if(numbers >= 1) {
				return g_SApp->WriteFileToOMS(rpt_id,"AlarmReport",fileName);
			}
		}
	}
	catch(Exception& e){
		std::cout << "Exception when doFaultSimpleReport " << e.getDescription().c_str() << std::endl;
	}
	return false;
}
bool CSimulator::doDownloadValue(ObId id){
	Database* pdatabase = g_SApp->getDatabase();
	if( NULL == pdatabase ){
		return false;
	}
	if(id == 0LL)
		return false;
	OType otRet = pdatabase->extractOType(id);
	if(otRet != g_otLogicalDevice ){
		return false;
	}
	bool bRet = true;
	ObId* ids = NULL; 
	try{
		LinkData lnkData = id;
		Condition cond(g_atParentLink,EQ,&lnkData);
		//INGPoint
		OType otINGPoint = pdatabase->matchOType("INGPoint");
		int numbers = pdatabase->find(otINGPoint,&cond,1);
		if(numbers > 0){
			ids = new ObId[numbers + 5];
			try{
				pdatabase->find(otINGPoint,&cond,1,ids,numbers);
				AType atDownloadIntValue = pdatabase->matchAType("DownloadIntValue");
				AType atActualIntValue = pdatabase->matchAType("ActualIntValue");
				for(int i = 0; i < numbers;i++)
				{
					IntegerData idata = 0;
					IntegerData idata2 = 0;
					pdatabase->read(ids[i],atDownloadIntValue,&idata);
					pdatabase->read(ids[i],atActualIntValue,&idata2);
//					pdatabase->write(ids[i],atActualIntValue,&idata,PUT_IF_NOT_EQUAL);
					m_delayWrites<<new DelayWriteData(pdatabase,ids[i],atActualIntValue,idata.clone(),PUT_IF_NOT_EQUAL);

					if(idata != idata2){
						StringData strAddress = "";
						AType atProtocolAddress = pdatabase->matchAType("ProtocolAddress"); 
						pdatabase->read(ids[i],atProtocolAddress,&strAddress);
						QString expValue = QString::fromUtf8(OMString(idata).c_str());
						if(((std::string)strAddress).find("Tmms$setVal") != std::string::npos){
							double dData = ((double)idata)/1000;
							expValue.sprintf("%.3f",dData);
						}
						this->TraceLogInfo(tr("Download INGPoint Value"),ids[i],INFO_TYPE_SUCC,expValue);
					}
				}
			}
			catch(...){
				bRet = false;
			}
			delete [] ids;
			ids = NULL;
		}
		//ASGPoint
		OType otASGPoint = pdatabase->matchOType("ASGPoint");
		numbers = pdatabase->find(otASGPoint,&cond,1);
		if(numbers > 0){
			ids = new ObId[numbers + 5];
			try{
				pdatabase->find(otASGPoint,&cond,1,ids,numbers);
				AType atDownloadFloatValue = pdatabase->matchAType("DownloadFloatValue");
				AType atActualFloatValue = pdatabase->matchAType("ActualFloatValue");
				for(int i = 0; i < numbers;i++)
				{
					FloatData fdata = 0.0f;
					FloatData fdata2 = 0.0f;
					pdatabase->read(ids[i],atDownloadFloatValue,&fdata);
					pdatabase->read(ids[i],atActualFloatValue,&fdata2);
//					pdatabase->write(ids[i],atActualFloatValue,&fdata,PUT_IF_NOT_EQUAL);
					m_delayWrites<<new DelayWriteData(pdatabase,ids[i],atActualFloatValue,fdata.clone(),PUT_IF_NOT_EQUAL);

					if(fabs((double)fdata - (double)fdata2) > 0.00001f){
						AType atPricision = pdatabase->matchAType("Pricision");
						StringData strPricision = "";
						pdatabase->read(ids[i],atPricision,&strPricision);
						QString expValue = QString("%1").arg(OMString(fdata).c_str()) ;

						QString strp = QString(((std::string)strPricision).c_str());
						if(!strp.isEmpty() && strp.indexOf(".") != -1){
							QStringList list = strp.split(".");
							int pri = list[1].toUInt();
							if(pri==1){
								expValue.sprintf("%.1f",(double)(fdata));
							}
							else if(pri==2){
								expValue.sprintf("%.2f",(double)(fdata));
							}
							else if(pri==3){
								expValue.sprintf("%.3f",(double)(fdata));
							}
							else if(pri==4){
								expValue.sprintf("%.4f",(double)(fdata));
							}
							else if(pri==5){
								expValue.sprintf("%.5f",(double)(fdata));
							}
						}
						this->TraceLogInfo(tr("Download ASGPoint Value"),ids[i],INFO_TYPE_SUCC,expValue);
					}
				}
			}
			catch(...){
				bRet = false;
			}
			delete [] ids;
			ids = NULL;
		}
		//STGPoint
		OType otSTGPoint = pdatabase->matchOType("STGPoint");
		numbers = pdatabase->find(otSTGPoint,&cond,1);
		if(numbers > 0){
			ids = new ObId[numbers + 5];
			try{
				pdatabase->find(otSTGPoint,&cond,1,ids,numbers);
				AType atDownloadStringValue = pdatabase->matchAType("DownloadStringValue");
				AType atActualStringValue = pdatabase->matchAType("ActualStringValue");
				for(int i = 0; i < numbers;i++)
				{
					StringData sdata = "";
					StringData sdata2 = "";
					pdatabase->read(ids[i],atDownloadStringValue,&sdata);
					pdatabase->read(ids[i],atActualStringValue,&sdata2);
//					pdatabase->write(ids[i],atActualStringValue,&sdata,PUT_IF_NOT_EQUAL);
					m_delayWrites<<new DelayWriteData(pdatabase,ids[i],atActualStringValue,sdata.clone(),PUT_IF_NOT_EQUAL);

					if(sdata != sdata2){
						QString expValue = QString::fromUtf8(OMString(sdata).c_str());
						this->TraceLogInfo(tr("Download STGPoint Value"),ids[i],INFO_TYPE_SUCC,expValue);
					}
				}
			}
			catch(...){
				bRet = false;
			}
			delete [] ids;
			ids = NULL;
		}
	}
	catch(...){
		bRet = false;
	}
	if(ids)
		delete [] ids;
	ids = NULL;
	return bRet;
}

QString CSimulator::GetStringByTriggerValue(int trigger){
	QString ret = "";
	switch(trigger){
		case 0:
			ret = tr("SetTime");
			break;
		case 1:
			ret = tr("All Quary");
			break;
		case 2:
			ret = tr("Call Value");
			break;
		case 3:
			ret = tr("Select Download Value");
			break;
		case 4:
			ret = tr("Operate Download Value");
			break;
		case 5:
			ret = tr("Cancel Download Value");
			break;
		case 6:
			ret = tr("Call Runing Area");
			break;
		case 7:
			ret = tr("Select Download Area");
			break;
		case 8:
			ret = tr("Operate Download Area");
			break;
		case 9:
			ret = tr("Cancel Download Area");
			break;
		case 10:
			ret = tr("Call SPGPoints");
			break;
		case 11:
			ret = tr("Call Protect Analog");
			break;
		case 12:
			ret = tr("Call Fault List");
			break;
		case 13:
			ret = tr("Call Fault File");
			break;
		case 14:
			ret = tr("Signal Reset");
			break;
		case 15:
			ret = tr("Call General File List");
			break;
		case 16:
			ret = tr("Call General File");
			break;
		default:
			break;
	}
	return ret;
}
void CSimulator::createMenuToolbar()
{
	actStart = new QAction( QIcon(":/images/start.png"), tr("Start"),this );
	actStop = new QAction( QIcon(":/images/stop.png"), tr("Stop"),this );
	actPause = new QAction( QIcon(":/images/pause.png"), tr("Pause"),this );

	actReset = new QAction( QIcon(":/images/reset.png"), tr("Reset"),this );
	actRefresh = new QAction( QIcon(":/images/refresh.png"), tr("Refresh"),this );
	actClose = new QAction( QIcon(":/images/exit.png"), tr("Close"),this );
	actAbout = new QAction( QIcon(":/images/about.png"), tr("&About"),this );
	actClear = new QAction( QIcon(":/images/clear.png"), tr("Clear"),this );
	actHelp = new QAction( QIcon(":/images/help.png"), tr("relaysets help"),this );
	actEnableSimRelay = new QAction( QIcon(":/images/enable.png"), tr("relay enable"),this );
	actEditFaultXml = new QAction( QIcon(":/images/fault.png"),tr("Edit Fault xml"),this );
	actEditRelayXml = new QAction( QIcon(":/images/relay.png"),tr("Edit Relay xml"),this );
	actReloadRelays = new QAction( QIcon(":/images/reload.png"), tr("Reload"),this );
	actReloadFault = new QAction( QIcon(":/images/reload.png"), tr("Reload"),this );
	actIniFaultConvertToXml = new QAction( QIcon(":/images/convert.png"), tr("Ini Convert"),this );
	actFaultToolBar = new QAction( tr("dmSimulate"),this );
	actRelayToolBar = new QAction( tr("dmRelay"),this );
	actLogInfo = new QAction( tr("LogInfo"),this );
	actCycleWindow = new QAction( tr("Cycle window"),this );

	actSetData = new QAction(tr("Set Data"), this);
	actDataBlock = new QAction(tr("Data Block"), this);

	actFaultToolBar->setCheckable(true);
	actRelayToolBar->setCheckable(true);

	actCycleWindow->setCheckable(true);
	actLogInfo->setCheckable(true);
	actStop->setEnabled(false);
	actPause->setEnabled(false);

	connect( actStart,SIGNAL( triggered() ),this,SLOT( onStart() ) );
	connect( actStop,SIGNAL( triggered() ),this,SLOT( onStop() ) );
	connect( actPause,SIGNAL( triggered() ),this,SLOT( onPause() ) );

	connect( actReset,SIGNAL( triggered() ),this,SLOT( onReset() ) );
	connect( actRefresh,SIGNAL( triggered() ),this,SLOT( onRefresh() ) );
	connect( actClose,SIGNAL( triggered() ),this,SLOT( onClose() ) );
	connect( actAbout,SIGNAL( triggered() ),this,SLOT( onAbout() ) );
	connect( actClear,SIGNAL( triggered() ),this,SLOT( onClear() ) );
	connect( actFaultToolBar,SIGNAL( triggered() ),this,SLOT( onShowToolBar() ) );
	connect( actRelayToolBar,SIGNAL( triggered() ),this,SLOT( onShowToolBar() ) );
	connect( actLogInfo,SIGNAL( triggered() ),this,SLOT( onLogInfo() ) );
	connect( actCycleWindow,SIGNAL( triggered() ),this,SLOT( onCycleWindow() ) );

	connect( actHelp,SIGNAL( triggered() ),this,SLOT( onHelp() ) );
	connect( actEnableSimRelay,SIGNAL( triggered() ),this,SLOT( onEnableSimRelay() ) );

	connect( actEditFaultXml,SIGNAL( triggered() ),this,SLOT( onEditFaultXml() ) );
	connect( actEditRelayXml,SIGNAL( triggered() ),this,SLOT( onEditRelayXml() ) );
	
	connect( actReloadRelays,SIGNAL( triggered() ),this,SLOT( onReloadRelays() ) );
	connect( actReloadFault,SIGNAL( triggered() ),this,SLOT( onReloadFault() ) );
	connect( actIniFaultConvertToXml,SIGNAL( triggered() ),this,SLOT( onIniFaultConvertToXml() ) );

	connect(actSetData, SIGNAL(triggered()), this, SLOT(onSetData()));
	connect(actDataBlock, SIGNAL(triggered()), this, SLOT(onDataBlock()));

	
	QMenu* fileMenu = menuBar()->addMenu(tr("&File"));
	fileMenu->addAction(actStart );
	fileMenu->addAction(actPause );
	fileMenu->addAction(actStop );
	fileMenu->addSeparator();
	fileMenu->addAction( actReset );
	fileMenu->addAction( actRefresh );
	fileMenu->addSeparator();
	fileMenu->addAction( actClose );

	QMenu* editMenu = menuBar()->addMenu(tr("&Edit"));

	editMenu->addAction(actEditFaultXml );
	editMenu->addAction(actEditRelayXml );
	editMenu->addSeparator();
	editMenu->addAction(actIniFaultConvertToXml);
	
	connect( editMenu,SIGNAL( aboutToShow() ),this,SLOT( onAboutShowEditMenu() ) );
	
	QMenu* viewMenu = menuBar()->addMenu(tr("&View"));
	viewMenu->addAction( actFaultToolBar );
	viewMenu->addAction( actRelayToolBar );
	viewMenu->addSeparator();
	viewMenu->addAction( actCycleWindow );
	viewMenu->addSeparator();
	viewMenu->addAction( actLogInfo );
	connect( viewMenu,SIGNAL( aboutToShow() ),this,SLOT( onAboutShowViewMenu() ) );

	QMenu* debugMenu = menuBar()->addMenu(tr("&Debug"));
	debugMenu->addAction(actSetData);
	//debugMenu->addAction(actDataBlock);

	QMenu* helpMenu = menuBar()->addMenu(tr("&Help"));
	helpMenu->addAction( actHelp );
	helpMenu->addSeparator();
	helpMenu->addAction( actAbout );
}
void CSimulator::onClose()
{
	close();
}
void CSimulator::onEnableSimRelay(){
	 m_bSimRelayEnabled = !m_bSimRelayEnabled;
	QPushButton* btn = (QPushButton*)(m_relayToolBar->widgetForAction(actEnableSimRelay));
	btn->setDown(m_bSimRelayEnabled);
	this->TraceLogInfo(tr("%1 relay simulate.").arg(m_bSimRelayEnabled?tr("enable"):tr("disable")));
}

void CSimulator::onClear(){
	if(m_logWidget){
		m_logWidget->clearContents();
		m_logWidget->setRowCount(0);
	}
}
void CSimulator::onTableMenu(QTableWidgetItem* item ,const QPoint& point ){
	QMenu menu;
	menu.addAction(actClear);
	menu.exec(point);
}
void CSimulator::onEditFaultXml(){
	char* env = getenv( "CPS_ENV" );
	QString strEnv( env );
	QString fileName( strEnv + "/etc/dmsimulator.xml" );
	m_xmlEditor->setType(XML_TYPE_FAULT);
	if(m_xmlEditor->open(fileName))
		m_xmlEditor->show();
}
void CSimulator::onEditRelayXml(){
	char* env = getenv( "CPS_ENV" );
	QString strEnv( env );
	QString fileName( strEnv + "/etc/dmrelays.xml" );
	m_xmlEditor->setType(XML_TYPE_RELAY);
	if(m_xmlEditor->open(fileName))
		m_xmlEditor->show();
}
void CSimulator::onReloadRelays(){
	m_relayMap.clear();
	this->readRelaySetting();
	RelayItem rlyItem;
	GetRelayItems(rlyItem);
	InitRelayTree(rlyItem);
	rlyItem.clear();
}
void CSimulator::onReloadFault(){
	this->onStop();
	this->CancelFaultNotify();
	this->readSetting();
	this->InitFaultTree();
	this->refreshCurValue();
	this->registerChangeNotification();
}

void CSimulator::onAbout()
{
	QString strdesc( tr("fault simulator toos for dms test\n dms simulate set in \"$CPS_ENV/etc/dmsimulator.xml\" \n simulate relay set in \"$CPS_ENV/etc/dmrelays.xml\"\n copyright sac") );
	QString strtext( tr("Version: %1 \n %2")
			.arg( CPS_ONLINEADDITION_VERSION_STR )
			.arg( strdesc ) );
	 
	QMessageBox::about( this,tr("About"),strtext );
}
void CSimulator::onHelp(){
/**
QString strrelayHelp = tr("simulate relay config file(dmrelays.ini)'s contents such as this:");

	strrelayHelp = strrelayHelp + QString("\n#simulate relay configs\n#attention : only support LogicalDevice or IED/SubStation\n[RelaySettings]\ncounts=2\nObjectId1=107374184655\nObjectId2=115964117561\n...\n\n");
	 
	QString strfaultHelp = tr("simulate fault config file(dmsimulator.ini)'s contents such as this:"); 

	strfaultHelp = strfaultHelp + QString("\n[control%1]\nAtype=FieldState\nObjectId=133144125538\nValue=0\nms=1000\ntest=1\n\n[control%2]\nAtype=FieldState\nObjectId=133144125539\nValue=1\nms=1000\ntest=1\n...\n");

	QMessageBox::information( this,tr("Relay Help"),strrelayHelp + strfaultHelp ); 
/**/
	if(m_helpWindow){
		m_helpWindow->show();
	}
	else{
		m_helpWindow = new QMainWindow();

		QString strrelayHelp = tr("simulate relay config file(dmrelays.xml)'s contents such as this:\n");
		QByteArray ba;
		QTextStream out(&ba);
		out.setCodec("UTF-8");
		out << "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n";
		out << "<!--only support LogicalDevice and IED/SubStation.the description can be ignored.-->\n";
		out << "<dmrelays>\n";
		out << "    <relay objectid=\"107374184655\" description=\"LogicalDevice\"/>\n"; 
		out << "    <relay objectid=\"115964117561\" description=\"IED\"/>\n"; 
		out << "</dmrelays>\n";
		out.flush();

		QString strfaultHelp = tr("simulate fault config file(dmsimulator.xml)'s contents such as this:\n");
		QByteArray bas;
		QTextStream outs(&bas);
		outs.setCodec("UTF-8");
		outs << "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n";
		outs << "<!--the @ms is wait time span,unit is \"ms\". the description can be ignored.-->\n";
		outs << "<dmsimulator>\n";

		QString strText( tr("test %1").arg(1) );
		outs << "    <group name=\"" << strText <<"\"" << " description=\"Fault 1 Transient fault.\">\n";
		outs << "        <item atype=\"FieldState\"" \
			<< " objectid=\"133144125538\"" \
			<< " value=\"0\"" \
			<< " ms=\"1000\""\
			<< " description=\"FTU183 S1 Break Trip.\"/>\n";
		outs << "        <item atype=\"FieldState\"" \
			<< " objectid=\"133144125539\"" \
			<< " value=\"1\"" \
			<< " ms=\"1000\""\
			<< " description=\"FTU183 S1 Break overcurrent.\"/>\n";
		outs << "        <item atype=\"FieldState\"" \
			<< " objectid=\"133144125541\"" \
			<< " value=\"1\"" \
			<< " ms=\"1000\""\
			<< " description=\"FTU183 B Break overcurrent.\"/>\n";
	
		outs << "        <item atype=\"FieldState\"" \
			<< " objectid=\"133144125538\"" \
			<< " value=\"1\"" \
			<< " ms=\"1000\""\
			<< " description=\"\"/>\n";
		outs << "    </group>\n";

		strText = QString( tr("test %1").arg(2) );
		outs << "    <group name=\"" << strText <<"\"" << " description=\"Fault 2 branch fault.\">\n";
		outs << "        <item atype=\"FieldState\"" \
			<< " objectid=\"133144125532\"" \
			<< " value=\"0\"" \
			<< " ms=\"1000\""\
			<< " description=\"S1-2 Break Trip.\"/>\n";
		outs << "        <item atype=\"FieldState\"" \
			<< " objectid=\"133144125533\"" \
			<< " value=\"1\"" \
			<< " ms=\"1000\""\
			<< " description=\"S1-2 Break overcurrent.\"/>\n";
		outs << "        <item atype=\"FieldState\"" \
			<< " objectid=\"133144125563\"" \
			<< " value=\"1\"" \
			<< " ms=\"100\""\
			<< " description=\"A1-2 Break overcurrent.\"/>\n";
	
		outs << "        <item atype=\"FieldState\"" \
			<< " objectid=\"133144125567\"" \
			<< " value=\"1\"" \
			<< " ms=\"100\""\
			<< " description=\"B1-2 Break overcurrent.\"/>\n";
		outs << "    </group>\n";

		outs << "</dmsimulator>\n";
		outs.flush();

		QWidget* wgt1 = new QWidget(this);
		QWidget* wgt2 = new QWidget(this);

		QLabel* lbRelay = new QLabel(strrelayHelp,this);
		lbRelay->setMaximumHeight(30);
		QTextBrowser* brRelay = new QTextBrowser(wgt1);
//		QPlainTextEdit* brRelay = new 	QPlainTextEdit(wgt1);
		brRelay->setPlainText(QString::fromUtf8(ba));
   

		brRelay->setWordWrapMode(QTextOption::NoWrap);
  		XmlSyntaxHighlighter* phi1 = new XmlSyntaxHighlighter(brRelay->document());
		QFontMetrics ftm(brRelay->font());
		brRelay->setTabStopWidth(ftm.width("    "));

		QLabel* lbFault = new QLabel(strfaultHelp,wgt2);
		lbFault->setMaximumHeight(30);
		QTextBrowser* brFault = new QTextBrowser(wgt2);
		brFault->setPlainText(QString::fromUtf8(bas));

		brFault->setWordWrapMode(QTextOption::NoWrap);
  		XmlSyntaxHighlighter* phi2 = new XmlSyntaxHighlighter(brFault->document());
		QFontMetrics ftm1(brFault->font());
		brFault->setTabStopWidth(ftm1.width("    "));

		QVBoxLayout*  mainlayout1 = new QVBoxLayout;
		mainlayout1->addWidget(lbRelay);
		mainlayout1->addWidget(brRelay,2);

		wgt1->setLayout(mainlayout1);
		wgt1->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);

		QVBoxLayout* mainlayout2 = new QVBoxLayout;
		mainlayout2->addWidget(lbFault);
		mainlayout2->addWidget(brFault,2);

		wgt2->setLayout(mainlayout2);
		wgt2->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);

		QSplitter* split = new QSplitter(Qt::Vertical,this);
		split->addWidget(wgt1);
		split->addWidget(wgt2);
		split->setStretchFactor(0, 24); 
		split->setStretchFactor(1, 50);
		m_helpWindow->setCentralWidget(split);

		m_helpWindow->setWindowTitle(tr("help"));
		m_helpWindow->resize(780,500);
		m_helpWindow->show();
	}
}
void CSimulator::onAboutShowViewMenu()
{
	actCycleWindow->setChecked(m_pCycleWindow->isVisible()); 
	actLogInfo->setChecked(m_logWidget->isVisible());
	actFaultToolBar->setChecked(m_faultToolBar->isVisible());
	actRelayToolBar->setChecked(m_relayToolBar->isVisible());
}
void CSimulator::onAboutShowEditMenu(){
}

void CSimulator::onShowToolBar()
{
	if(actFaultToolBar->isChecked()){
		m_faultToolBar->show();
		pTreeMainWnd->show();
	}
	else{
		m_faultToolBar->hide();
		pTreeMainWnd->hide();
	}
	if(actRelayToolBar->isChecked()){
		m_relayToolBar->show();
		pRelayMainWnd->show();
	}
	else{
		m_relayToolBar->hide();
		pRelayMainWnd->hide();
	}
}
void CSimulator::onLogInfo()
{
	if(actLogInfo->isChecked()){
		m_logWidget->show();
	}
	else{
		m_logWidget->hide();
	}
}
void CSimulator::onCycleWindow()
{
	if(actCycleWindow->isChecked()){
		m_pCycleWindow->show();
	}
	else{
		m_pCycleWindow->hide();
	}
}

void CSimulator::onTimeout()
{
	if(m_bPaused)
		return;
	m_cnt++;
	if( m_cnt >= m_total ){ 
		m_cnt = 0;
		m_total = 0;
		
		Database* pDatabase = g_SApp->getDatabase();
		if( NULL == pDatabase ){
			return;
		}
		bool hasNext = true;
		OMSTime curtm = OMSTime(OMSTime::CURRENT);
		timespec_t tm = (timespec_t)curtm;
		while(hasNext){
			CIniPoint* pIniPoint = m_taskPointList.takeFirst();
			Data* pData = NULL;
			try{
				//setCurrentRowById( pIniPoint->m_Id );
				QTreeWidgetItem* item = getRowBylpPointer((qulonglong)pIniPoint);
				if(item){
					pTree->setCurrentItem(item);
					item->setSelected(true);
				}

				Request req;
//				Request reqs[2];
				AType atType = pDatabase->matchAType( pIniPoint->m_strtype.toLocal8Bit().data() );
			
				pData = pDatabase->createData(atType);
				*pData = OMString(pIniPoint->m_Value.toUtf8().constData());
				req.set( pIniPoint->m_Id, atType, pData,NULL,0,0,&tm );
				pDatabase->write( &req,1 );
				if(atType == g_atFieldState){
				//	req.set( pIniPoint->m_Id, g_atSOEState, pData,0,0,PUT_IF_NOT_EQUAL );
				//	pDatabase->write(&req,1 );
					IntegerData iData = OMString(pIniPoint->m_Value.toUtf8().constData());
					pDatabase->write(pIniPoint->m_Id, g_atSOEState, &iData,PUT_IF_NOT_EQUAL,&tm );
				}
			}
			catch( Exception & e ){
				std::cout<<"exception when write onTimeout(), "<<e.getDescription()<<std::endl;
			}
			if(pData)
				delete pData;
			pData = NULL;
			hasNext = false;
			int icnt = m_taskPointList.count();
			if( icnt > 0 ){
				CIniPoint* pIniPoint = m_taskPointList.at( 0 );
				if(pIniPoint->m_ms < 10){
					hasNext = true;
					quint64 addMs = pIniPoint->m_ms;
					quint64 nextNs = tm.tv_nsec + addMs * 1000 * 1000;
					tm.tv_nsec = nextNs%(1000*1000*1000);
					tm.tv_sec += nextNs/(1000*1000*1000);
				}
			}
		}
		
		int icnt = m_taskPointList.count();
		if( icnt > 0 ){
			CIniPoint* pIniPoint = m_taskPointList.at( 0 );
			m_cnt = 0;
			m_total = pIniPoint->m_ms / LOOP_TIMER_EPALSE;
			if( m_total <= 1 ){
				m_total = 1;
			}
		}else{
			stopSimulator();
			m_timer->stop();
			QApplication::restoreOverrideCursor ();
		}
	}
}
void CSimulator::resetExecuteState(ObId logicalDeviceId){
	Database* db = g_SApp->getDatabase();
	if( NULL == db ||logicalDeviceId <= 0 ){
		return;
	}	
	OType otTypes[] = {g_otDPCPoint,g_otAPCPoint,g_otBSCPoint,0};
	int index = 0;
	IntegerData iExecuteState = 0;
	while(otTypes[index] != 0){
		Condition cond;
		LinkData lnkData = logicalDeviceId;
		cond.set(g_atParentLink,EQ,&lnkData);
		ObId ids[100] = {0};
		ObId startObId = START_SEARCH;
		int number = 100;		
		while(number >= 100){
			try{
				number = db->find(otTypes[index],&cond,1,ids,100,startObId);
				if(number > 100)
					number = 100;
				for(int i = 0; i <number;i++){
					IntegerData iState = 0;
					Request req;
					timespec_t write_time;
					req.set(ids[i],g_atExecuteState,&iState,0,0,0,&write_time);
					try{
						db->read(&req,1);
						if(iState != iExecuteState){
							OMSTime time_now = OMSTime(OMSTime::CURRENT);
							OMSTime tm = OMSTime(write_time);
							if(abs(time_now.getSeconds() - tm.getSeconds()) >= 60){
								db->write(ids[i],g_atExecuteState,&iExecuteState,PUT_IF_NOT_EQUAL);
							}
						}
					}
					catch(...){
					}
				}
				startObId = ids[99];
			}
			catch(...){
				break;
			}
		}
		index++;
	}
}
void CSimulator::onCheckLdCommState(){
	Database* db = g_SApp->getDatabase();
	if( !m_bSimRelayEnabled || NULL == db ){
		return;
	}	
	IntegerData iData = 1;
	foreach(ObId id,m_relayMap.values()){
		OType ot = db->extractOType(id);
		if(ot == g_otLogicalDevice){
			try{
				db->write(id,g_atCommStateA,&iData,PUT_IF_NOT_EQUAL);
				db->write(id,g_atCommStateB,&iData,PUT_IF_NOT_EQUAL);
			}
			catch(Exception& e){
				std::cout<<"onCheckLdCommState [1] exception  "<<e.getDescription()<<std::endl;
			}
			resetExecuteState(id);
		}
		else if(ot == g_otIED || ot == g_otSubStation){
			try{
				LinkData lnkData = id;
				Condition cond(g_atParentLink,EQ,&lnkData);
				int numbers = db->find(g_otLogicalDevice,&cond,1);
				ObId* ids = new ObId[numbers + 10];
				db->find(g_otLogicalDevice,&cond,1,ids,numbers);
				for(int i = 0;i <numbers;i++ ){
					try{
						db->write(ids[i],g_atCommStateA,&iData,PUT_IF_NOT_EQUAL);
						db->write(ids[i],g_atCommStateB,&iData,PUT_IF_NOT_EQUAL);
					}
					catch(Exception& e){
						std::cout<<"onCheckLdCommState[2] exception  "<<e.getDescription()<<std::endl;
					}
					resetExecuteState(ids[i]);
				}
				delete [] ids;
			}
			catch(Exception& e){
				std::cout<<"onCheckLdCommState [3] exception  "<<e.getDescription()<<std::endl;
			}		
		}
	}
}
bool CSimulator::setCheckGroups(QStringList& list){
	QTreeWidgetItem* item = pTree->topLevelItem(0);
	if(item == NULL)
		return false;
	int counts = item->childCount();
	if(counts <= 0)
		return false;

	for(int i = 0; i < counts;i++){
		item->child( i )->setCheckState(0,Qt::Unchecked);
	}
	foreach(QString value,list){
		bool ok = false;
		int index = value.toUInt(&ok);
		if(ok && index < counts){
			item->child(index)->setCheckState(0,Qt::Checked);
		}
	}
	return true;
}
///////////////////////////////////////////////////////////////////////////
CycleFaultWindow::CycleFaultWindow(QWidget * parent, Qt::WindowFlags flags )
:QMainWindow(parent,flags),m_nIndex(-1),m_nLoop(0),m_timeCount(0)
{
	Initor();
	onLoad();
}
CycleFaultWindow::~CycleFaultWindow()
{
}

void CycleFaultWindow::Initor(){
	actAdd = new QAction( QIcon(":/images/add.png"), tr("Add"),this );
	actDelete = new QAction( QIcon(":/images/delete.png"), tr("Del"),this );
	actClear = new QAction( QIcon(":/images/clear.png"), tr("Clear"),this );

	actStart = new QAction( QIcon(":/images/start.png"), tr("Start"),this );
	actStop = new QAction( QIcon(":/images/stop.png"), tr("Stop"),this );
	actSave = new QAction( QIcon(":/images/save.png"), tr("Save"),this );
	actLoad = new QAction( QIcon(":/images/load.png"), tr("Load"),this );

	QLabel* labe0 = new QLabel(tr("Time:"),this);
	lineTimeEpase = new QLineEdit("5",this);
	lineTimeEpase->setValidator(new QIntValidator(1,120,lineTimeEpase));
	lineTimeEpase->setMaximumWidth(60);
	QLabel* label_min = new QLabel(tr("min"),this);
	label_min->setMaximumWidth(30);

	QLabel* label1 = new QLabel(tr("wait:"),this);
	labelMsg = new QLabel("",this);
	progressBar = new QProgressBar(this);
	progressBar->setValue(0);
	progressBar->setOrientation(Qt::Vertical);
	progressBar->setMaximumWidth(15);
	
	QWidget* widget = new QWidget(this);
	labe0->setMaximumWidth(60);
	label1->setMaximumWidth(60);
	QGridLayout* mainLayout = new QGridLayout;
	mainLayout->addWidget(labe0,0,0,1,1);
	mainLayout->addWidget(lineTimeEpase,0,1,1,1);
	mainLayout->addWidget(label_min,0,2,1,1);
	mainLayout->addWidget(progressBar,0,3,2,1);

	mainLayout->addWidget(label1,1,0,1,1);
	mainLayout->addWidget(labelMsg,1,1,1,2);
	widget->setLayout(mainLayout);
	widget->setMaximumHeight(60);
	widget->setMaximumWidth(180);

	pTree = new TreeWidget;
	pTree->setItemDelegate(new VariantDelegate(this));
	QStringList titleList;
	titleList << "*" << tr("index") << tr("reset") << tr("fault group list");
	pTree->setColumnCount( 4 );
	pTree->setHeaderLabels( titleList );
	pTree->setColumnWidth( 0,32 );
	pTree->setColumnWidth( 1,80 );
	pTree->setColumnWidth( 2,60 );
	pTree->setColumnWidth( 3,180 );
	pTree->setRootIsDecorated(false);
//	pTree->setEditTriggers(QAbstractItemView::AllEditTriggers);
	pTree->setSelectionMode(QAbstractItemView::ExtendedSelection);

	connect( actAdd,SIGNAL( triggered() ),this,SLOT( onAdd() ) );
	connect( actDelete,SIGNAL( triggered() ),this,SLOT( onDel() ) );
	connect( actClear,SIGNAL( triggered() ),this,SLOT( onClear() ) );
	connect( actStart,SIGNAL( triggered() ),this,SLOT( onStart() ) );
	connect( actStop,SIGNAL( triggered() ),this,SLOT( onStop() ) );
	connect( actSave,SIGNAL( triggered() ),this,SLOT( onSave() ) );
	connect( actLoad,SIGNAL( triggered() ),this,SLOT( onLoad() ) );

	connect(pTree,SIGNAL(itemChanged(QTreeWidgetItem *, int)),this,SLOT(onContentChanged(QTreeWidgetItem *, int)));
	
	timer = new QTimer(this);
	timer->setInterval(500);
	connect( timer,SIGNAL(timeout() ),this,SLOT( onTimeout() ) );

	QToolBar* ptoolbar = this->addToolBar( tr("ToolBar") );
	ptoolbar->setAllowedAreas( Qt::AllToolBarAreas );
	ptoolbar->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
	ptoolbar->toggleViewAction()->setEnabled(false);
	ptoolbar->addAction( actAdd );
	ptoolbar->addAction( actDelete );
	ptoolbar->addAction( actClear );
	ptoolbar->addSeparator();
	ptoolbar->addAction( actSave );
	ptoolbar->addAction( actLoad );
	ptoolbar->addSeparator();
	ptoolbar->addWidget( widget );

	ptoolbar->addSeparator();
	ptoolbar->addAction( actStart );
	ptoolbar->addAction( actStop );

	actStart->setEnabled(false);
	actStop->setEnabled(false);
	
	this->setCentralWidget(pTree);
}

void CycleFaultWindow::onAdd(){
	QList<QTreeWidgetItem* > items = pTree->selectedItems();
	QTreeWidgetItem* item = new QTreeWidgetItem();
	int index = pTree->topLevelItemCount();
	if(items.size() > 0){
		index = pTree->indexOfTopLevelItem(items.at(0));
	}
	
	pTree->insertTopLevelItem(index,item);

	item->setText(1,QString::number(pTree->topLevelItemCount()));
	QCheckBox* box = new QCheckBox(pTree);
	pTree->setItemWidget(item,2,box);
	connect( box,SIGNAL(toggled(bool)),this,SLOT( onContentChanged(bool)));

	item->setFlags(item->flags() | Qt::ItemIsEditable);
	item->setData(3,Qt::UserRole,QString());
	
	for(int i = 0; i < pTree->topLevelItemCount();i++){
		QTreeWidgetItem* item = pTree->topLevelItem(i);
		item->setText(1,QString::number(i+1));
	}
	
	actStart->setEnabled(true);
	actSave->setEnabled(true);
}
void CycleFaultWindow::onDel(){
	QList<QTreeWidgetItem* > items = pTree->selectedItems();
	if(items.size() > 0){
		this->blockSignals(true);
		foreach(QTreeWidgetItem* item,items){
			int index = pTree->indexOfTopLevelItem (item);
			pTree->takeTopLevelItem(index);
			delete item;
		}
		actStart->setEnabled(pTree->topLevelItemCount() > 0);
		for(int i = 0; i < pTree->topLevelItemCount();i++){
			QTreeWidgetItem* item = pTree->topLevelItem(i);
			item->setText(1,QString::number(i+1));
		}
		this->blockSignals(false);
		actSave->setEnabled(true);
	}
}

void CycleFaultWindow::onClear(){
	this->blockSignals(true);
	pTree->clear();
	actStart->setEnabled(false);
	actSave->setEnabled(true);
	this->blockSignals(false);
}
void CycleFaultWindow::onContentChanged(QTreeWidgetItem *item, int col){
	if(col==2||col==3){
		actSave->setEnabled(true);
	}
}
void CycleFaultWindow::onContentChanged(bool){
	actSave->setEnabled(true);
}
void CycleFaultWindow::onStart(){
	if(StartNext()){
		lineTimeEpase->setEnabled(false);
		actAdd->setEnabled(false);
		actDelete->setEnabled(false);
		actClear->setEnabled(false);

		actStart->setEnabled(false);
		actStop->setEnabled(true);
		int min = lineTimeEpase->text().toUInt();
		progressBar->setRange(0,min*60);
		progressBar->setValue(min*60);
		timer->start();
	}
}

void CycleFaultWindow::onStop(){
	timer->stop();
	m_nIndex = -1;
	m_timeCount = 0;
	g_pCSimulator->onStop();
	actStart->setEnabled(true);
	actStop->setEnabled(false);

	lineTimeEpase->setEnabled(true);
	actAdd->setEnabled(true);
	actDelete->setEnabled(true);
	actClear->setEnabled(true);

	labelMsg->setText("");
	progressBar->setValue(0);
}
bool CycleFaultWindow::StartNext()
{
	m_timeCount = 0;
	int maxIndex = pTree->topLevelItemCount();
	if(maxIndex==0){
		return false;
	}
	if(m_nIndex >= 0 && m_nIndex < maxIndex){
		pTree->topLevelItem(m_nIndex)->setIcon(0,QIcon());
	}
	m_nIndex++;
	if(m_nIndex >= maxIndex){
		m_nIndex = 0;
	}
	QTreeWidgetItem* item = pTree->topLevelItem(m_nIndex);
	QStringList list = item->data(3,Qt::UserRole).toString().split(",",QString::SkipEmptyParts);
	if(list.size() <=0)
		return true;
	if(!g_pCSimulator->setCheckGroups(list)){ 
		return false;
	}
	QCheckBox* btn = (QCheckBox*)(pTree->itemWidget(item,2));
	if(btn && btn->isChecked()){
		g_pCSimulator->onReset();
		ACE_OS::sleep(ACE_Time_Value(0,(ACE_OS::rand()%500 + 100))*1000);
	}
	g_pCSimulator->onStart();
	pTree->setCurrentItem(item);
	item->setIcon(0,QIcon(":/images/current.png"));
	return true;
}

void CycleFaultWindow::onTimeout(){
	m_nLoop++;

	if(m_nIndex >= 0 && m_nIndex < pTree->topLevelItemCount()){
		QTreeWidgetItem* item = pTree->topLevelItem(m_nIndex);
		if(item)
			item->setIcon(0,m_nLoop%2==0?QIcon(":/images/current.png"):QIcon());
	}
	if(m_nLoop%2 != 0){
		return;
	}
	m_nLoop = 0;

	m_timeCount++;
	int min = lineTimeEpase->text().toUInt();
	int mark = min * 60;
	mark -= m_timeCount;
	
	if(mark <= 0){
		m_timeCount = 0;
		if(!StartNext()){
			this->onStop();
			return;
		}
	}

	progressBar->setValue(min*60-m_timeCount);
	QString str;
	str.sprintf("%02d:%02d:%02d",mark/3600,(mark%3600)/60,mark%60,m_nIndex,pTree->topLevelItemCount());
	labelMsg->setText(str);
}
void CycleFaultWindow::onSave(){
	char* env = getenv( "CPS_ENV" );
	QString strEnv( env );
	QString fileName( strEnv + "/etc/dmcycle.xml" );
	QFile file(fileName);
	if(0 != file.open(QIODevice::ReadWrite|QIODevice::Truncate|QIODevice::Text))
	{
		QTextStream out(&file);
		out.setCodec("UTF-8");
		out << "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n";
		out << "<dmcycle>\n";
		int ncounts = pTree->topLevelItemCount();
		for( int i=0;i<ncounts;i++ ){
			QTreeWidgetItem* item = pTree->topLevelItem(i);
			bool reset = ((QCheckBox*)(pTree->itemWidget(item,2)))->isChecked();
			QString content = item->text(3);
			out << "    <item reset=\"" << reset<<"\"" \
				<< " content=\"" << content << "\"/>\n";
		}
		out << "</dmcycle>\n";
		file.close();
	}
	actSave->setEnabled(false);
}
void CycleFaultWindow::onLoad(){
	this->blockSignals(true);
	char* env = getenv( "CPS_ENV" );
	QString strEnv( env );
	QString fileName( strEnv + "/etc/dmcycle.xml" );
	this->onClear();
    XmlObject * xmlObject = SimConfHelper::loadXmlObject(fileName);
    if(xmlObject){
		if( xmlObject->name == "dmcycle") {
			foreach(XmlObject * config,xmlObject->children)
			{
				if(config->name == "item") {
					bool reset = config->attrib("reset").toUInt();
					QString content = config->attrib("content");
					QTreeWidgetItem* item = new QTreeWidgetItem( pTree );
					item->setText(1,QString::number(pTree->topLevelItemCount()));
					QCheckBox* pCheckBox = new QCheckBox(pTree);
					pTree->setItemWidget(item,2,pCheckBox);
					if(reset) 
						pCheckBox->setChecked(true);
					connect( pCheckBox,SIGNAL(toggled(bool)),this,SLOT( onContentChanged(bool)));
					item->setFlags(item->flags() | Qt::ItemIsEditable);
					item->setText(3,content);
					item->setData(3,Qt::UserRole,content);
									
				}
			}
		}
		delete xmlObject;
    }
	actStart->setEnabled(pTree->topLevelItemCount()>0);	
	this->blockSignals(false);
	actSave->setEnabled(false);
}

bool CSimulator::sortList(QList<RemoteDpsPoint* >& list)
{
	int count = list.count(); 
	for(int i = 0; i < count;i++)
	{
		RemoteDpsPoint* temp1 = list.at(i); 
		for(int j = i+1;j < count;j++){
			RemoteDpsPoint* temp2 = list.at(j);
			if(temp1->remoteIndex > temp2->remoteIndex){
				list.replace(i,temp2);
				list.replace(j,temp1);
				temp1 = temp2;
			}
		}
	}
	return true;
}

bool CSimulator::sortList(QList<RemoteMvPoint* >& list)
{
	int count = list.count(); 
	for(int i = 0; i < count;i++)
	{
		RemoteMvPoint* temp1 = list.at(i); 
		for(int j = i+1;j < count;j++){
			RemoteMvPoint* temp2 = list.at(j);
			if(temp1->remoteIndex > temp2->remoteIndex){
				list.replace(i,temp2);
				list.replace(j,temp1);
				temp1 = temp2;
			}
		}
	}
	return true;
}

bool CSimulator::ObId_Is_OType_Of(ObId obid,OType ot)
{
	Database*  db = g_SApp->getDatabase ();
	if (db != 0) {
		try{
			OType obid_ot = db->extractOType(obid);
			return obid_ot == ot;
		}
		catch(...){
			;//do nothing
		}
	}
	return false;
}

bool CSimulator::generateXMLFile()
{
	bool ret = false;
	//QList<RemoteDpsPoint*> DPSPointList;
	//QList<RemoteMvPoint*> MVPointList;
	Database* db = g_SApp->getDatabase();
	OType otRCS = db->matchOType("RCS");
	ObId rcsId = 0;
	int count = 0;
	try{
		count = db->find(otRCS, NULL, 0, 0);
	}catch(Exception &e){

	}
	if (count != 1)
		return false;
	try{
		count = db->find(otRCS, NULL, 0, &rcsId, count, START_SEARCH);
	}catch(Exception &e){

	}

	AType atChilrenList = db->matchAType("ChildrenList");
	OType otRemoteStation = db->matchOType("RemoteStation");
	ContainerData conDatas;
	try{
		db->read(rcsId, atChilrenList, &conDatas);
	}catch(Exception &e){

	}
	OType otSection = db->matchOType("Section");
	OType otRemoteDpsPoint = db->matchOType("RemoteDPSPoint");
	OType otRemoteMvPoint = db->matchOType("RemoteMVPoint");
	AType atIndexNo = db->matchAType("IndexNo");
	AType atName = db->matchAType("Name");
	OType otChannel = db->matchOType("RemoteChannel");
	AType atLink = db->matchAType("ObjectLink");
	AType atDescription = db->matchAType("Description");
	

	for (int ii = 0; ii < conDatas.getNumberOfElements(); ii++)
	{
		ObId id = conDatas.getObIds()[ii];
		if (!ObId_Is_OType_Of(id, otRemoteStation))
			continue;
		PointTable* ptable = new PointTable;
		ptable->remoteStation = id;
		m_pPointTable.append(ptable);

		ContainerData sec;
		try{
			db->read(id, atChilrenList, &sec);
		}catch(Exception &e){

		}

		//DpsPointInfo *dps = new DpsPointInfo;
		//MvPointInfo *mv = new MvPointInfo;
		PointInfo *pinfo = new PointInfo;
		pinfo->remoteStationId = id;
		for (int jj = 0; jj < sec.getNumberOfElements(); jj++)
		{
			ObId childId = sec.getObIds()[jj];
			if (ObId_Is_OType_Of(childId, otChannel))
			{
				pinfo->channelId << childId;
				continue;
			}
			ContainerData remoteIds;
			try{
				db->read(childId, atChilrenList, &remoteIds);
			}catch(Exception &e){

			}
			for (int kk = 0; kk < remoteIds.getNumberOfElements(); kk++)
			{
				ObId remoteId = remoteIds.getObIds()[kk];
				if (ObId_Is_OType_Of(remoteId, otRemoteDpsPoint))
				{
					RemoteDpsPoint *dpspoint = new RemoteDpsPoint;
					IntegerData idata; StringData strData; LinkData lData;
					try{
						db->read(remoteId, atIndexNo, &idata);
						db->read(remoteId, atName, &strData);
						db->read(remoteId, atLink, &lData);
					}catch(Exception &e){

					}
					dpspoint->remoteId = remoteId;
					dpspoint->remoteIndex = idata;
					dpspoint->linkId = lData;
					dpspoint->desc = QString::fromUtf8(OMString(strData).c_str());
					strData = "";
					try{
						db->write(dpspoint->linkId, atDescription, &strData);
					}catch(Exception &e){

					}
					dpspoint->linkDesc = QString::fromUtf8(OMString(strData).c_str());
					dpspoint->value = 0;
					pinfo->dpslist << dpspoint;
				}
				else if (ObId_Is_OType_Of(remoteId, otRemoteMvPoint))
				{
					RemoteMvPoint *mvpoint = new RemoteMvPoint;LinkData lData;
					IntegerData idata;StringData strData;
					try{
						db->read(remoteId, atIndexNo, &idata);
						db->read(remoteId, atName, &strData);
						db->read(remoteId, atLink, &lData);
					}catch(Exception &e){

					}
					mvpoint->remoteId = remoteId;
					mvpoint->remoteIndex = remoteId;
					mvpoint->linkId = lData;
					mvpoint->desc = QString::fromUtf8(OMString(strData).c_str());
					strData = "";
					try{
						db->write(mvpoint->linkId, atDescription, &strData);
					}catch(Exception &e){

					}
					mvpoint->linkDesc = QString::fromUtf8(OMString(strData).c_str());
					mvpoint->value = 5.0;
					pinfo->mvlist << mvpoint;
				}
			}
		}
		sortList(pinfo->dpslist);
		sortList(pinfo->mvlist);
		pointinfo << pinfo;
	}
	
	foreach(PointTable* ptable, m_pPointTable)
	{
		foreach(PointInfo* pinfo, pointinfo)
		{
			if (ptable->remoteStation == pinfo->remoteStationId)
			{
				ptable->dpstable = new QTableWidget();;
				ptable->dpstable->setColumnCount(4);
				QStringList headerList;
				headerList << "PointNumber" << "RemoteName" << "LinkName" << "CurrentValue";
				ptable->dpstable->setHorizontalHeaderLabels(headerList);
				int tmp = pinfo->dpslist.size();
				ptable->dpstable->setRowCount(tmp);
				int ii = 0;
				foreach(RemoteDpsPoint* dpspoint, pinfo->dpslist)
				{
					short index = dpspoint->remoteIndex;
					QString name = dpspoint->desc;
					QTableWidgetItem *pindexitem = new QTableWidgetItem(QString::number(index));
					QTableWidgetItem *pnameitem = new QTableWidgetItem(name);
					QTableWidgetItem* pblockitem;
					if (dpspoint->linkDesc.isEmpty())
						pblockitem = new QTableWidgetItem(QString::number(0));
					else
						pblockitem = new QTableWidgetItem(QString::number(1));
					ptable->dpstable->setItem(ii, 0, pindexitem);
					ptable->dpstable->setItem(ii, 1, pnameitem);
					ptable->dpstable->setItem(ii, 2, pblockitem);
					ii++;
				}

				ptable->mvtable = new QTableWidget();;
				ptable->mvtable->setColumnCount(4);
				ptable->mvtable->setHorizontalHeaderLabels(headerList);
				tmp = pinfo->mvlist.size();
				ptable->mvtable->setRowCount(tmp);
				ii = 0;
				foreach(RemoteMvPoint* mvpoint, pinfo->mvlist)
				{
					short index = mvpoint->remoteIndex;
					QString name = mvpoint->desc;
					QTableWidgetItem *pindexitem = new QTableWidgetItem(QString::number(index));
					QTableWidgetItem *pnameitem = new QTableWidgetItem(name);
					QTableWidgetItem* pblockitem;
					if (mvpoint->linkDesc.isEmpty())
						pblockitem = new QTableWidgetItem(QString::number(0));
					else
						pblockitem = new QTableWidgetItem(QString::number(1));
					ptable->mvtable->setItem(ii, 0, pindexitem);
					ptable->mvtable->setItem(ii, 1, pnameitem);
					ptable->mvtable->setItem(ii, 2, pblockitem);
					ii++;
				}	
			}
		}
	}

	dialog = new QWidget();
	dialog->resize(800, 500);
	dialog->setWindowTitle(tr("Set Data"));
	
	/*Qt::WindowFlags flags=Qt::Dialog;

	flags |=Qt::WindowMinimizeButtonHint;
	flags |=Qt::WindowMaximizeButtonHint;*/
	dialog->setWindowFlags(Qt::WindowStaysOnTopHint);

	layout = new QHBoxLayout();

	QTreeWidget* pTree = new QTreeWidget(this);
	pTree->setColumnCount(1);
	pTree->setHeaderLabel(tr("RemoteStattion"));
	//pTree->setFixedWidth(200);


	foreach(PointInfo* pinfo, pointinfo)
	{
		StringData str;
		try{
			AType atName = db->matchAType("Name");
			db->read(pinfo->remoteStationId, atName, &str);
		}catch(Exception &e){

		}
		QStringList stationList;
		stationList << QString::fromUtf8(((OMString)str).c_str());
		QTreeWidgetItem *root = new QTreeWidgetItem(stationList);
		foreach(ObId channel, pinfo->channelId)
		{
			try{
				AType atName = db->matchAType("Name");
				db->read(channel, atName, &str);
			}catch(Exception &e){

			}
			QStringList channelList;
			channelList << QString::fromUtf8(((OMString)str).c_str());
			QTreeWidgetItem *channelItem = new QTreeWidgetItem(channelList);
			root->addChild(channelItem);
		}

		QStringList dpsstr;
		dpsstr << tr("&DPSPoint");
		QStringList mvstr;
		mvstr << tr("&MVPoint");
		QStringList ctrlstr;
		ctrlstr << tr("&CtrlPoint");
		QStringList ytstr;
		ytstr << tr("&YTPoint");

		QTreeWidgetItem *dddps = new QTreeWidgetItem(dpsstr);
		QTreeWidgetItem *ddmv = new QTreeWidgetItem(mvstr);
		QTreeWidgetItem *ddctrl = new QTreeWidgetItem(ctrlstr);
		QTreeWidgetItem *ddyt = new QTreeWidgetItem(ytstr);

		root->addChild(dddps);
		root->addChild(ddmv);
		root->addChild(ddctrl);
		root->addChild(ddyt);

		root->setData(0, Qt::UserRole, pinfo->remoteStationId);
		pTree->addTopLevelItem(root);
	}

	QDockWidget* navi = new QDockWidget(this);
	navi->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
	//navi->setWindowTitle("12333"/*navigationEle.attribute("name")*/);
	navi->setFeatures(QDockWidget::AllDockWidgetFeatures);
	addDockWidget(Qt::LeftDockWidgetArea, navi);
	navi->setWidget(pTree);
	//navi->setFixedWidth(200);

	layout->addWidget(navi);
	//layout->addWidget(/*setDataWidget*/m_pPointTable.at(0)->table.at(0));
	

	dialog->setLayout(layout);

	connect(pTree, SIGNAL(itemClicked(QTreeWidgetItem*, int)), this, SLOT(onTreeClicked(QTreeWidgetItem*)));

	foreach(PointTable* ptable, m_pPointTable)
	{
		layout->addWidget(ptable->dpstable);
		ptable->dpstable->setVisible(false);
		layout->addWidget(ptable->mvtable);
		ptable->mvtable->setVisible(false);
		connect(ptable->dpstable, SIGNAL(cellChanged(int, int)), this, SLOT(onTableCellChanged(int, int)));
		connect(ptable->mvtable, SIGNAL(cellChanged(int, int)), this, SLOT(onTableCellChanged(int, int)));
	}

	//char* env = getenv( "CPS_ENV" );
	//QString strEnv( env );
	//QString fileName( strEnv + "/etc/dmsimulator.xml" );
	//QFile file_save(fileName);
	//if(0 != file_save.open(QIODevice::ReadWrite|QIODevice::Truncate|QIODevice::Text))
	//{
	//	QTextStream out(&file_save);
	//	out.setCodec("UTF-8");
	//	out << "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n";
	//	out << "<dmsimulator>\n";

	//	foreach(PointInfo *pPoint, pointinfo)
	//	{
	//		ObId remoteId = pPoint->remoteStationId;
	//		StringData remoteData;
	//		try{
	//			db->read(remoteId, atName, &remoteData);
	//		}catch(Exception &e){

	//		}
	//		QString tmpRemote = QString::fromUtf8(((OMString)remoteData).c_str()) + QString("_");
	//		foreach(ObId id, pPoint->channelId)
	//		{
	//			StringData strData;
	//			try{
	//				db->read(id, atName, &strData);
	//			}catch(Exception &e){

	//			}
	//			QString tmpdps = tmpRemote + QString::fromUtf8(((OMString)strData).c_str()) + QString("_YX");
	//			out << "    <group name=\"" << tmpdps <<"\"" << " description=\"\">\n";
	//			foreach(RemoteDpsPoint* remote, pPoint->dpslist)
	//			{
	//				out << "        <item atype=\"" << "SOEState" <<"\"" \
	//					<< " objectid=\"" << remote->linkId << "\"" \
	//					<< " value=\""<< 0/*remote->value*/ << "\""\
	//					<< " ms=\""<< 1000 << "\""\
	//					<< " description=\"" << remote->desc << "\"/>\n";

	//				out << "        <item atype=\"" << "SOEState" <<"\"" \
	//					<< " objectid=\"" << remote->linkId << "\"" \
	//					<< " value=\""<< 1/*remote->value*/ << "\""\
	//					<< " ms=\""<< 1000 << "\""\
	//					<< " description=\"" << remote->desc << "\"/>\n";
	//			}
	//			out << "    </group>\n";

	//			QString tmpmv = tmpRemote + QString::fromUtf8(((OMString)strData).c_str()) + QString("_YC");
	//			out << "    <group name=\"" << tmpmv <<"\"" << " description=\"\">\n";
	//			foreach(RemoteMvPoint* remote, pPoint->mvlist)
	//			{
	//				out << "        <item atype=\"" << "OriginalValue" <<"\"" \
	//					<< " objectid=\"" << remote->linkId << "\"" \
	//					<< " value=\""<< remote->value << "\""\
	//					<< " ms=\""<< 1000 << "\""\
	//					<< " description=\"" << remote->desc << "\"/>\n";
	//			}
	//			out << "    </group>\n";
	//		}
	//	}

	//	/*out << "    <group name=\"" << "YXDB" <<"\"" << " description=\"\">\n";
	//	foreach(RemoteDpsPoint* pPoint, DPSPointList){

	//	out << "        <item atype=\"" << "SOEValue" <<"\"" \
	//	<< " objectid=\"" << pPoint->remoteId << "\"" \
	//	<< " value=\""<< 0 << "\""\
	//	<< " ms=\""<< 10 << "\""\
	//	<< " description=\"" << "YX" << "\"/>\n";
	//	}

	//	out << "    <group name=\"" << "YCDB" <<"\"" << " description=\"\">\n";
	//	foreach(RemoteMvPoint* pPoint, MVPointList){

	//	out << "        <item atype=\"" << "SOEValue" <<"\"" \
	//	<< " objectid=\"" << pPoint->remoteId << "\"" \
	//	<< " value=\""<< 0 << "\""\
	//	<< " ms=\""<< 10 << "\""\
	//	<< " description=\"" << "YX" << "\"/>\n";
	//	}
	//	out << "    </group>\n";*/
	//	
	//	out << "</dmsimulator>\n";
	//	file_save.close();
	//	/*QApplication::restoreOverrideCursor ();
	//	QMessageBox::information(this,tr("tips"),tr("convert fault simulate configs sucessed."));*/
	//}
	///*else{
	//QApplication::restoreOverrideCursor ();
	//QMessageBox::warning(this,tr("warning"),tr("convert fault simulate configs failed."));
	//}*/

	return ret;
}

void CSimulator::setTableVisible(ObId remoteId, short index)
{
	foreach(PointTable* ptable, m_pPointTable)
	{
		ptable->dpstable->setVisible(false);
		ptable->mvtable->setVisible(false);
		if (index == 2)
			continue;
		if (ptable->remoteStation == remoteId && index == 0)  //0 means yx
		{
			ptable->dpstable->setVisible(true);
		}
		else if (ptable->remoteStation == remoteId && index == 1)  //0 means yc
		{
			ptable->mvtable->setVisible(true);
		}
	}
}