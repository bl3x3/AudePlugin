这份教程整合了 AudeX 软件的基础操作、基础二次开发流程以及进阶的带有 Qt UI 交互界面的插件开发流程，帮助您快速掌握 AudeX 的开发方式。

## 一、 AudeX 软件核心功能简介

* 
**自主数字实体 CAD 理念:** AudeX 致力于构建数字实体模型的自主行为能力，探索智能、高效的新一代 CAD 系统 。


* 
**视图与模型交互:** 软件提供直观的模型树节点面板进行属性编辑，并支持多模式显示切换、模型缩放、无死角旋转以及 Office/WPS 等多套界面风格自定义 。


* 
**智能装配系统:** 支持零件自动装配与爆炸视图生成，全面覆盖几何和机械约束 。通过 IFP（接口特征对）绑定面板，用户可以灵活选择特征、辅面并将其添加至特征组，实现装配关系的精准定义 。


* 
**数字孪生与仿真:** 具备孪生体验证闭环能力，支持数字孪生模型的一键导入、虚实信号映射配置以及直接点击运动副执行匀速旋转等运动仿真操作 。



---

## 二、 基础二次开发：创建自定义插件项目

基于官方提供的演示模板，您可以快速搭建纯代码逻辑的后台插件。

**1. 准备与重命名项目**

* 在项目目录中找到并复制 `DemoPlugin` 文件夹，将其重命名为您需要开发的功能名称，例如 `CreatePoint` 。


* 进入该文件夹，将所有带有 `DemoPlugin` 字样的文件（包括 `.vcxproj`, `.vcxproj.filters`, `.vcxproj.user` 等）全部重命名为 `CreatePoint` 。


* 为避免历史编译冲突，请彻底删除该目录下的 `x64` 文件夹 。



**2. 代码工程全局替换**

* 打开 Visual Studio 2017，选择“文件” -> “打开” -> “项目/解决方案”，加载 `CreatePoint.vcxproj` 。


* 打开 `CreatePoint.h` 文件，双击选中代码中的 `Demo` 关键词，按下 `Ctrl+H` 呼出替换菜单，在“整个解决方案”范围内将其替换为 `CreatePoint` 。


* 使用同样的方式，将代码中原有的 `CreatePointPlugin` 宏定义全局替换为 `CreatePoint` 。



**3. 编写业务逻辑与测试**

* 在 `CreatePoint.cpp` 文件中的 `execute()` 函数体内，编写您的 C++ 与 OpenCASCADE 业务代码（例如定义并生成一个圆锥体模型） 。


* 通过菜单栏的“生成” -> “生成解决方案”(F7) 编译项目，并在控制台确认生成成功 。


* 点击“本地 Windows 调试器”启动 AudeX，在软件界面新建一个文档后，点击快捷功能区的 `CreatePoint` 插件按钮，即可在 3D 视图区看到生成的模型 。



---

## 三、 进阶二次开发：开发带 Qt UI 界面的插件

为了实现更复杂的参数输入（例如输入三维坐标来创建空间点），我们需要引入 Qt Creator 制作界面并与 VS 插件项目进行混合编译。

**1. 使用 Qt Creator 制作参数面板**

* 打开 Qt Creator 创建新项目，模板选择 `Qt Widgets Application`，名称设定为 `CreatePointDlg`，构建系统务必选择 `qmake` 。


* 在类信息（Class Information）配置页，将 Base class 修改为 `QDialog` 并勾选 `Generate form` 选项以生成 UI 布局文件 。


* 在 Kit Selection 中，选中 `Desktop Qt 5.14.2 MSVC2017 64bit` 后完成项目创建 。


* 在左侧项目树双击 `createpointdlg.ui` 文件进入设计师界面 。


* 从左侧工具箱拖拽 `Label`（修改文本为 x值、y值、z值）、`Line Edit`（作为输入框）以及 `Push Button`（修改文本为“生成”）至主面板，并调整其布局 。


* 选中各个 `Line Edit` 输入框，在右侧属性栏将其 `ObjectName` 修改为具有辨识度的名字（如 `xlineEdit`, `ylineEdit`, `zlineEdit`），以便后续代码调用 。


* 点击顶部工具栏的配置连接图标（信号与槽模式），按住鼠标左键从“生成”按钮拖出引线到对话框空白处，将按钮的 `clicked()` 信号绑定至对话框的 `close()` 或 `accept()` 槽函数上 。



**2. VS 项目环境与 CMake 配置**

* 找到 Qt 项目生成的 `createpointdlg.cpp`、`createpointdlg.h`、`createpointdlg.ui` 三个文件，复制并粘贴到您的 AudeX 插件项目（`CreatePoint`）的 `src` 文件夹下 。


* 打开插件项目中的 `CMakeLists.txt`，将 `.ui` 文件的路径追加到 `LOCAL_UI_SOURCES` 变量中，并利用 `QT5_WRAP_UI` 宏将其包裹以参与编译 。


* 在 VS2017 中右键您的项目，选择“添加” -> “现有项”，将放入 `src` 目录的三个 Qt 文件添加到工程中 。


* 
**配置 MOC 编译：** 找到包含 `Q_OBJECT` 宏的头文件 `createpointdlg.h`，右键点击“属性”，在“常规” -> “项类型”一栏中，将其更改为 `Qt Meta-Object Compiler (moc)` 确保 Qt 元对象系统正常工作 。


* 右键项目打开 `Qt Project Settings`，在 `Qt Modules` 配置项中下拉勾选 `Widgets` 模块 。



**3. 代码交互逻辑实现**

* 
**配置对话框头文件 (`createpointdlg.h`):** 包含 `gui/gui_document.h` 头文件，为 `CreatePointDlg` 构造函数增加 `AudeX::GuiDocument *guiDoc` 参数。声明业务函数 `void createPoint();`，以及对应的成员变量 `AudeX::GuiDocument *m_guiDoc;` 。


* 
**实现坐标读取与点渲染 (`createpointdlg.cpp`):** 在 `createPoint()` 函数内部，捕获三个 Line Edit 控件输入的文本，调用 `.toDouble()` 方法转换为浮点数。利用获取的 $x$、$y$、$z$ 坐标值实例化 `gp_Pnt` 对象，并将其转换封装为 `Geom_CartesianPoint` 与 `AIS_Point`。最后，设置节点颜色为红色，并调用 `m_guiDoc->graphicsScene()->addObject(aisPoint)` 将点推入渲染场景 。


* 
**关联插件主入口 (`CreatePoint.cpp`):** 在 `execute()` 函数中拦截插件触发动作，首先使用 `doc = this->currentGuiDocument();` 获取当前文档上下文，随后实例化 UI 对象 `_dlg = new CreatePointDlg(doc);`，调用 `_dlg->show();` 展示面板，并调用 `_dlg->createPoint();` 激活渲染逻辑 。



**4. 编译与真机运行验证**

* 右键项目选择“属性”，在“调试”面板中，确保“命令”路径指向主程序 `..\AudeX\AudeX.exe`，并将“工作目录”设置为 `$(ProjectDir)` 。


* 编译项目（F7 键）直到输出提示 1 个生成成功，然后点击“本地 Windows 调试器”启动程序 。


* 在 AudeX 内新建文件并点击 `CreatePoint` 插件，软件将会弹出您设计的 UI 面板 。


* 在对应的输入框中填入测试坐标（例如 6, 6, 6），点击面板上的“生成”按钮，3D 视图中就会渲染出一个带颜色的坐标点模型，表明二次开发插件功能正常运转 。