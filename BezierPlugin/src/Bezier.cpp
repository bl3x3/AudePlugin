#include "Bezier.h"
#include "BezierDialog.h"
#include <qdebug.h>
#include "gui/gui_document.h"

int Bezier::execute() {
    auto doc = this->currentGuiDocument();
    if (doc) {
        BezierDialog dlg(doc);
        dlg.exec();
    } else {
        qDebug() << "Bezier Generator: no active document";
    }
    return 0;
}

QString Bezier::name() {
    return QString("Bezier Generator");
}

QString Bezier::information() {
    return QString("Generates Bezier curves and surfaces from control points");
}

QString Bezier::icon() {
    return QString(":/icon/icon/setText.svg");
}