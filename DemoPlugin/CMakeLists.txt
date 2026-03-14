cmake_minimum_required(VERSION 3.8)

get_filename_component(CURRENT_DIR ${CMAKE_CURRENT_LIST_FILE} DIRECTORY)# 获取当前文件夹路径
get_filename_component(FOLDER_NAME ${CURRENT_DIR} NAME)# 获取文件夹名称
project(${FOLDER_NAME} LANGUAGES CXX)

set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_CXX_STANDARD 17)

set(CMAKE_PREFIX_PATH ${G_QT_PATH})
set(CMAKE_AUTOMOC OFF)
set(CMAKE_AUTORCC OFF)
set(CMAKE_AUTOUIC OFF)

include_directories(${CMAKE_CURRENT_BINARY_DIR})

include_directories(${CMAKE_BINARY_DIR})

add_compile_options(${G_EXTRA_COMPILE_OPTIONS})

add_definitions(-D_HAS_STD_BYTE=0)

set(DLL_TO_Plugin_Path  ON)


if(MSVC)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${CMAKE_CXX_MSVC_EXTRA_FLAGS}")
endif()

find_package(Qt5 COMPONENTS
  Core
  Gui
  Widgets
  REQUIRED)

set(ExtraLibrary 
    ${G_PLUGIN_LABRARY_PATH}/cross
    ${G_PLUGIN_LABRARY_PATH}/Mayo
    ${G_PLUGIN_LABRARY_PATH}/OpenCASCADE-7.7.0
)
set(CURRENT_CORE_PATHs
    ${CMAKE_CURRENT_LIST_DIR}
)

set(CURRENT_INCLUDE_FILES "")
set(CURRENT_SOURCE_FILES "")
foreach(i ${CURRENT_CORE_PATHs})
	find_include_source_files(${i} INCLUDE_FILEs SOURCE_FILEs)
	list(APPEND CURRENT_INCLUDE_FILES ${INCLUDE_FILEs})
	list(APPEND CURRENT_SOURCE_FILES ${SOURCE_FILEs})
endforeach(i)
QT5_WRAP_CPP(MOC_SOURCES ${CURRENT_INCLUDE_FILES})
QT5_WRAP_UI(UI_SOURCES ${LOCAL_UI_SOURCES})


# 编译成动态链接库
add_library(${PROJECT_NAME} SHARED 
    ${CURRENT_INCLUDE_FILES}
    ${CURRENT_SOURCE_FILES}
    ${MOC_SOURCES}
    ${UI_SOURCES}
)

#库连接
set(ALL_ExtraLib_LIB_FILE)
set(ALL_ExtraLib_DLL_FILE)

#获取所有库文件
foreach(i ${ExtraLibrary})
    find_module_lib_dll(${PROJECT_NAME} ${i} LIB_FILEs DLL_FILEs)
    list(APPEND ALL_ExtraLib_DLL_FILE ${DLL_FILEs})
    list(APPEND ALL_ExtraLib_LIB_FILE ${LIB_FILEs})
endforeach(i)


target_link_libraries(${PROJECT_NAME}
    Qt5::Core
    Qt5::Gui
    Qt5::Widgets
    ${ALL_ExtraLib_LIB_FILE}
)

# 定义 OCCInterface_EXPORTS 宏，用于导出符号
target_compile_definitions(${PROJECT_NAME}
    PRIVATE DemoPlugin_EXPORTS
)

# 设置 Debug 模式下 DLL 文件名后缀
set_target_properties(${PROJECT_NAME} PROPERTIES DEBUG_POSTFIX "d")
