/****************************************************************************
** Meta object code from reading C++ file 'dashboardwindow.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.8.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../dashboardwindow.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'dashboardwindow.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.8.0. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {

#ifdef QT_MOC_HAS_STRINGDATA
struct qt_meta_stringdata_CLASSDashboardWindowENDCLASS_t {};
constexpr auto qt_meta_stringdata_CLASSDashboardWindowENDCLASS = QtMocHelpers::stringData(
    "DashboardWindow",
    "createNewGroup",
    "",
    "addExpense",
    "showBalances",
    "refreshGroups",
    "onGroupSelected",
    "index",
    "showUserProfile",
    "exportExpenses",
    "addGroupMember",
    "refreshExpenses",
    "groupId",
    "simplifyDebts",
    "logout",
    "removeMember",
    "deleteGroup",
    "deleteAccount",
    "showClearDebtsDialog"
);
#else  // !QT_MOC_HAS_STRINGDATA
#error "qtmochelpers.h not found or too old."
#endif // !QT_MOC_HAS_STRINGDATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSDashboardWindowENDCLASS[] = {

 // content:
      12,       // revision
       0,       // classname
       0,    0, // classinfo
      15,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,  104,    2, 0x08,    1 /* Private */,
       3,    0,  105,    2, 0x08,    2 /* Private */,
       4,    0,  106,    2, 0x08,    3 /* Private */,
       5,    0,  107,    2, 0x08,    4 /* Private */,
       6,    1,  108,    2, 0x08,    5 /* Private */,
       8,    0,  111,    2, 0x08,    7 /* Private */,
       9,    0,  112,    2, 0x08,    8 /* Private */,
      10,    0,  113,    2, 0x08,    9 /* Private */,
      11,    1,  114,    2, 0x08,   10 /* Private */,
      13,    0,  117,    2, 0x08,   12 /* Private */,
      14,    0,  118,    2, 0x08,   13 /* Private */,
      15,    0,  119,    2, 0x08,   14 /* Private */,
      16,    0,  120,    2, 0x08,   15 /* Private */,
      17,    0,  121,    2, 0x08,   16 /* Private */,
      18,    0,  122,    2, 0x08,   17 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,    7,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   12,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject DashboardWindow::staticMetaObject = { {
    QMetaObject::SuperData::link<QMainWindow::staticMetaObject>(),
    qt_meta_stringdata_CLASSDashboardWindowENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSDashboardWindowENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSDashboardWindowENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<DashboardWindow, std::true_type>,
        // method 'createNewGroup'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'addExpense'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'showBalances'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'refreshGroups'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onGroupSelected'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'showUserProfile'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'exportExpenses'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'addGroupMember'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'refreshExpenses'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'simplifyDebts'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'logout'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'removeMember'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'deleteGroup'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'deleteAccount'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'showClearDebtsDialog'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void DashboardWindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<DashboardWindow *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->createNewGroup(); break;
        case 1: _t->addExpense(); break;
        case 2: _t->showBalances(); break;
        case 3: _t->refreshGroups(); break;
        case 4: _t->onGroupSelected((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 5: _t->showUserProfile(); break;
        case 6: _t->exportExpenses(); break;
        case 7: _t->addGroupMember(); break;
        case 8: _t->refreshExpenses((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 9: _t->simplifyDebts(); break;
        case 10: _t->logout(); break;
        case 11: _t->removeMember(); break;
        case 12: _t->deleteGroup(); break;
        case 13: _t->deleteAccount(); break;
        case 14: _t->showClearDebtsDialog(); break;
        default: ;
        }
    }
}

const QMetaObject *DashboardWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *DashboardWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSDashboardWindowENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int DashboardWindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 15)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 15;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 15)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 15;
    }
    return _id;
}
QT_WARNING_POP
