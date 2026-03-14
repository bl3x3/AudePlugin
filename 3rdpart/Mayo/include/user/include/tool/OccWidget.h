#pragma once
#include <QtWidgets/QWidget>
#include "AIS_ViewController.hxx"
#include "TopAbs_ShapeEnum.hxx"
#include "V3d_Viewer.hxx"
#include "AIS_ViewCube.hxx"
#include "AIS_TextLabel.hxx"
#include "AIS_InteractiveContext.hxx"

class OccWidget : public QWidget, protected AIS_ViewController {
public:
    explicit OccWidget(QWidget* parent = nullptr);
    ~OccWidget();

public:
    enum OCCViewMode {
        VIEW_2D,
        VIEW_3D
    };

    enum OCCDrawMode {
        DRAW_POINT,
        DRAW_LINE,
        DRAW_RECT,
        DRAW_CIRCLE,
        DRAW_POLYLINE,
        DRAW_NOTHING
    };

    OCCViewMode _VIEW_MODE;
    OCCDrawMode _DRAW_MODE;

protected:
    enum Actions {
        Nothings,
        Panning,
        Zooming,
        Rotation,
        Selection,
    };

    Standard_Integer m_x;
    Standard_Integer m_y;
    Standard_Integer select_start_x;
    Standard_Integer select_start_y;
    Actions m_mode;
    Standard_Integer view_width = 0;  //视口窗体宽度
    Standard_Integer view_height = 0; //视口窗体高度

public:
    static OccWidget* getInstance(OccWidget* w = nullptr) {
        static OccWidget *pw = nullptr;
        if (w&&!pw){
            pw = w;
            w->show();
        }

        return pw;
    }

    Handle(AIS_InteractiveContext) get_AIS_Context();
    Handle(V3d_View) get_AIS_View();
    inline void DisplayObject(const Handle(AIS_InteractiveObject) & theIObj, const Standard_Integer theDispMode) const {
        myContext->Display(theIObj, theDispMode);
    }
    inline void EraseObject(const Handle(AIS_InteractiveObject) & theIObj, const Standard_Integer theDispMode) const { myContext->Erase(theIObj, theDispMode); }
    void adaptView();
    void clearDisplay();

public:
    /*模型切换为线框模式*/
    void onButtonWire();
    /*模型切换为实体模式*/
    void onButtonSolid();
    /*切换为模型的上部视角*/
    void onButtonUp();
    /*切换为模型的底部视角*/
    void onButtonBottom();
    /*切换为模型的左侧视角*/
    void onButtonLeft();
    /*切换为模型的右侧视角*/
    void onButtonRight();
    /*切换为模型的前面视角*/
    void onButtonFront();
    /*切换为模型的后面视角*/
    void onButtonBack();
    /*切换为模型的等轴测视角*/
    void onButtonSide();

public:
    virtual void setOccViewMode(OCCViewMode view_mode);
    virtual void setDrawMode(OCCDrawMode draw_mode);
    Handle(AIS_InteractiveContext) getContext() const { return myContext; }

private:
    Handle(V3d_View) m_view;
    Handle(V3d_Viewer) m_viewer;
    Handle(AIS_RubberBand) m_selection_rect;
    Handle(AIS_InteractiveContext) myContext;
    Handle(Graphic3d_GraphicDriver) m_graphic_driver;
    TopAbs_ShapeEnum m_current_select_mode = TopAbs_ShapeEnum::TopAbs_SHAPE;

protected:
    void paintEvent(QPaintEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    virtual QPaintEngine* paintEngine() const;
    void setSelectMode(TopAbs_ShapeEnum theMode);
    // 重写上下文菜单事件
    void rightButtonInit();
    class QMenu* mpMemu = nullptr;

protected:
    Handle(AIS_ViewCube) Create_AIS_ViewCube();
    Handle(AIS_TextLabel) Create_AIS_2DLabel(Standard_CString _str);
    void Create_AIS_Datum();

private:
    void labelOperate();
    void assembleBody();
    Q_OBJECT
signals:
    void drawPointSignal();
    void drawLineSignal();
    void drawCircleSignal();
    void drawRectSignal();
};