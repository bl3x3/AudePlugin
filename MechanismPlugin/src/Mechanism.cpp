#include "Mechanism.h"
#include "MechanismDialog.h"
#include <qdebug.h>
#include "gui/gui_document.h"

int Mechanism::execute() {
	auto doc = this->currentGuiDocument();
	if (doc) {
		MechanismDialog dlg(doc);
		dlg.exec();
	} else {
		qDebug() << "Mechanism Generator: no active document";
	}
	return 0;
}

QString Mechanism::name() {
	return QString::fromUtf8("智能运动机构建模");
}

QString Mechanism::information() {
	return QString::fromUtf8("生成四连杆、曲柄滑块、凸轮、齿轮等运动机构三维模型");
}

QString Mechanism::icon() {
	return QString(":/icon/icon/setText.svg");
}
