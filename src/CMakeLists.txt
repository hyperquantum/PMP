# Copyright (C) 2011-2026, Kevin André <hyperquantum@gmail.com>
#
# This file is part of PMP (Party Music Player).
#
# PMP is free software: you can redistribute it and/or modify it under the
# terms of the GNU General Public License as published by the Free Software
# Foundation, either version 3 of the License, or (at your option) any later
# version.
#
# PMP is distributed in the hope that it will be useful, but WITHOUT ANY
# WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
# FOR A PARTICULAR PURPOSE.  See the GNU General Public License for more
# details.
#
# You should have received a copy of the GNU General Public License along
# with PMP.  If not, see <http://www.gnu.org/licenses/>.

include_directories(${CMAKE_CURRENT_SOURCE_DIR})

set(PMP_COMMON_SOURCES
    common/audiodata.cpp
    common/commonmetatypes.cpp
    common/fileanalyzer.cpp
    common/filehash.cpp
    common/logging.cpp
    common/networkprotocol.cpp
    common/networkprotocolextensions.cpp
    common/networkutil.cpp
    common/obfuscator.cpp
    common/passwordstrengthevaluator.cpp
    common/powermanagement.cpp
    common/runners.cpp
    common/scrobblerstatus.cpp
    common/scrobblingprovider.cpp
    common/searchutil.cpp
    common/startstopeventstatus.cpp
    common/tagdata.cpp
    common/trackcriteria.cpp
    common/trackcriteriumevaluation.cpp
    common/trackcriteriuminqueries.cpp
    common/trackcriteriumsimplification.cpp
    common/tribool.cpp
    common/util.cpp
    common/versioninfo.cpp
)
set(PMP_COMMON_HEADERS
    common/powermanagement.h
)

set(PMP_CLIENT_SOURCES
    client/authenticationcontrollerimpl.cpp
    client/clientmetatypes.cpp
    client/collectionwatcherimpl.cpp
    client/currenttrackmonitorimpl.cpp
    client/dynamicmodecontrollerimpl.cpp
    client/generalcontrollerimpl.cpp
    client/historycontrollerimpl.cpp
    client/inactivitytimer.cpp
    client/labelscontrollerimpl.cpp
    client/localtrackidrepository.cpp
    client/playercontrollerimpl.cpp
    client/queuecontrollerimpl.cpp
    client/queueentryinfofetcher.cpp
    client/queueentryinfostorage.cpp
    client/queueentryinfostorageimpl.cpp
    client/queuehashesmonitor.cpp
    client/queuemonitor.cpp
    client/scrobblingcontrollerimpl.cpp
    client/searchquery.cpp
    client/searchrank.cpp
    client/servercapabilitiesimpl.cpp
    client/serverconnection.cpp
    client/serverdiscoverer.cpp
    client/serverinterface.cpp
    client/tracklabelscontroller.cpp
    client/trackserveridrepository.cpp
    client/userdatafetcher.cpp
    client/volumemediator.cpp
)
set(PMP_CLIENT_HEADERS
    client/abstractqueuemonitor.h
    client/authenticationcontroller.h
    client/authenticationcontrollerimpl.h
    client/collectionfetcher.h
    client/collectionwatcher.h
    client/collectionwatcherimpl.h
    client/currenttrackmonitor.h
    client/currenttrackmonitorimpl.h
    client/dynamicmodecontroller.h
    client/dynamicmodecontrollerimpl.h
    client/generalcontroller.h
    client/generalcontrollerimpl.h
    client/historycontroller.h
    client/historycontrollerimpl.h
    client/inactivitytimer.h
    client/labelscontroller.h
    client/labelscontrollerimpl.h
    client/playercontroller.h
    client/playercontrollerimpl.h
    client/queuecontroller.h
    client/queuecontrollerimpl.h
    client/queueentryinfofetcher.h
    client/queueentryinfostorage.h
    client/queueentryinfostorageimpl.h
    client/queuehashesmonitor.h
    client/queuemonitor.h
    client/scrobblingcontroller.h
    client/scrobblingcontrollerimpl.h
    client/serverconnection.h
    client/serverdiscoverer.h
    client/serverinterface.h
    client/trackidslistfetcher.h
    client/tracklabelscontroller.h
    client/userdatafetcher.h
    client/volumemediator.h
)

set(PMP_SERVER_SOURCES
    server/analyzer.cpp
    server/audiodevices.cpp
    server/collectionmonitor.cpp
    server/connectedclient.cpp
    server/database.cpp
    server/delayedstart.cpp
    server/dynamicmodecriteria.cpp
    server/dynamictrackgenerator.cpp
    server/filefinder.cpp
    server/filelocations.cpp
    server/generator.cpp
    server/hashidregistrar.cpp
    server/hashrelations.cpp
    server/history.cpp
    server/historystatistics.cpp
    server/labels.cpp
    server/lastfmscrobblingbackend.cpp
    server/lastfmscrobblingdataprovider.cpp
    server/player.cpp
    server/playerqueue.cpp
    server/preloader.cpp
    server/queueentry.cpp
    server/randomtrackssource.cpp
    server/resolver.cpp
    server/scrobbler.cpp
    server/scrobbling.cpp
    server/scrobblingbackend.cpp
    server/scrobblinghost.cpp
    server/selftest.cpp
    server/serverhealthmonitor.cpp
    server/serverinterface.cpp
    server/servermetatypes.cpp
    server/serversettings.cpp
    server/tcpserver.cpp
    server/tokenencoder.cpp
    server/trackgeneratorbase.cpp
    server/trackinfoproviderimpl.cpp
    server/trackrepetitionchecker.cpp
    server/trackstats.cpp
    server/userhashstatscache.cpp
    server/userhashstatscachefixer.cpp
    server/users.cpp
    server/wavetrackgenerator.cpp
)
set(PMP_SERVER_HEADERS
    server/analyzer.h
    server/audiodevices.h
    server/collectionmonitor.h
    server/connectedclient.h
    server/delayedstart.h
    server/dynamictrackgenerator.h
    server/filefinder.h
    server/generator.h
    server/history.h
    server/historystatistics.h
    server/labels.h
    server/lastfmscrobblingbackend.h
    server/player.h
    server/playerqueue.h
    server/preloader.h
    server/randomtrackssource.h
    server/resolver.h
    server/scrobbler.h
    server/scrobbling.h
    server/scrobblingbackend.h
    server/scrobblinghost.h
    server/serverhealthmonitor.h
    server/serverinterface.h
    server/serversettings.h
    server/tcpserver.h
    server/trackgeneratorbase.h
    server/trackrepetitionchecker.h
    server/userhashstatscachefixer.h
    server/users.h
    server/wavetrackgenerator.h
)

set(PMP_CMD_REMOTE_SOURCES
    cmd-remote/administrativecommands.cpp
    cmd-remote/commandbase.cpp
    cmd-remote/commandlineclient.cpp
    cmd-remote/commandparser.cpp
    cmd-remote/console.cpp
    cmd-remote/historycommands.cpp
    cmd-remote/labelcommands.cpp
    cmd-remote/miscellaneouscommands.cpp
    cmd-remote/playercommands.cpp
    cmd-remote/queuecommands.cpp
    cmd-remote/scrobblingcommands.cpp
)
set(PMP_CMD_REMOTE_HEADERS
    cmd-remote/administrativecommands.h
    cmd-remote/command.h
    cmd-remote/commandbase.h
    cmd-remote/commandlineclient.h
    cmd-remote/historycommands.h
    cmd-remote/labelcommands.h
    cmd-remote/miscellaneouscommands.h
    cmd-remote/playercommands.h
    cmd-remote/queuecommands.h
    cmd-remote/scrobblingcommands.h
)

set(PMP_DESKTOP_REMOTE_SOURCES
    desktop-remote/autopersonalmodeaction.cpp
    desktop-remote/clickablelabel.cpp
    desktop-remote/collectiontablemodel.cpp
    desktop-remote/collectionwidget.cpp
    desktop-remote/colors.cpp
    desktop-remote/colorswitcher.cpp
    desktop-remote/connectionwidget.cpp
    desktop-remote/delayedstartdialog.cpp
    desktop-remote/delayedstartnotification.cpp
    desktop-remote/desktop-remote-metatypes.cpp
    desktop-remote/dragdroputils.cpp
    desktop-remote/dynamicmodeparametersdialog.cpp
    desktop-remote/historymodel.cpp
    desktop-remote/loginwidget.cpp
    desktop-remote/mainwidget.cpp
    desktop-remote/mainwindow.cpp
    desktop-remote/notificationbar.cpp
    desktop-remote/playerhistorymodel.cpp
    desktop-remote/precisetrackprogressmonitor.cpp
    desktop-remote/queuemediator.cpp
    desktop-remote/queuemodel.cpp
    desktop-remote/scoreformatdelegate.cpp
    desktop-remote/scrobblingauthenticationdialog.cpp
    desktop-remote/searchdata.cpp
    desktop-remote/searchdialog.cpp
    desktop-remote/trackfilterwidgets.cpp
    desktop-remote/trackinfodialog.cpp
    desktop-remote/trackjudge.cpp
    desktop-remote/trackprogresswidget.cpp
    desktop-remote/useraccountcreationwidget.cpp
    desktop-remote/userforstatisticsdisplay.cpp
    desktop-remote/userpickerwidget.cpp
    desktop-remote/userscrobblingdialog.cpp
    desktop-remote/waitingspinnerwidget.cpp
    desktop-remote/widgetutils.cpp
)
set(PMP_DESKTOP_REMOTE_HEADERS
    desktop-remote/autopersonalmodeaction.h
    desktop-remote/clickablelabel.h
    desktop-remote/collectiontablemodel.h
    desktop-remote/collectionwidget.h
    desktop-remote/colorswitcher.h
    desktop-remote/connectionwidget.h
    desktop-remote/delayedstartdialog.h
    desktop-remote/delayedstartnotification.h
    desktop-remote/dynamicmodeparametersdialog.h
    desktop-remote/historymodel.h
    desktop-remote/loginwidget.h
    desktop-remote/mainwidget.h
    desktop-remote/mainwindow.h
    desktop-remote/notificationbar.h
    desktop-remote/playerhistorymodel.h
    desktop-remote/precisetrackprogressmonitor.h
    desktop-remote/queuemediator.h
    desktop-remote/queuemodel.h
    desktop-remote/scoreformatdelegate.h
    desktop-remote/scrobblingauthenticationdialog.h
    desktop-remote/searchdata.h
    desktop-remote/searchdialog.h
    desktop-remote/trackfilterwidgets.h
    desktop-remote/trackinfodialog.h
    desktop-remote/trackprogresswidget.h
    desktop-remote/useraccountcreationwidget.h
    desktop-remote/userforstatisticsdisplay.h
    desktop-remote/userpickerwidget.h
    desktop-remote/userscrobblingdialog.h
    desktop-remote/waitingspinnerwidget.h
)
set(PMP_DESKTOP_REMOTE_UIS
    desktop-remote/collectionwidget.ui
    desktop-remote/connectionwidget.ui
    desktop-remote/delayedstartdialog.ui
    desktop-remote/dynamicmodeparametersdialog.ui
    desktop-remote/loginwidget.ui
    desktop-remote/mainwidget.ui
    desktop-remote/notificationbar.ui
    desktop-remote/scrobblingauthenticationdialog.ui
    desktop-remote/searchdialog.ui
    desktop-remote/trackinfodialog.ui
    desktop-remote/useraccountcreationwidget.ui
    desktop-remote/userpickerwidget.ui
    desktop-remote/userscrobblingdialog.ui
)
set(PMP_DESKTOP_REMOTE_RESOURCES
    desktop-remote/mainwindow.qrc
)

qt_wrap_cpp(PMP_COMMON_MOCS ${PMP_COMMON_HEADERS})
qt_wrap_cpp(PMP_CLIENT_MOCS ${PMP_CLIENT_HEADERS})
qt_wrap_cpp(PMP_SERVER_MOCS ${PMP_SERVER_HEADERS})
qt_wrap_cpp(PMP_CMD_REMOTE_MOCS ${PMP_CMD_REMOTE_HEADERS})
qt_wrap_cpp(PMP_DESKTOP_REMOTE_MOCS ${PMP_DESKTOP_REMOTE_HEADERS})
qt_wrap_ui(PMP_DESKTOP_REMOTE_UICS ${PMP_DESKTOP_REMOTE_UIS})
qt_add_resources(PMP_DESKTOP_REMOTE_QRCS ${PMP_DESKTOP_REMOTE_RESOURCES})

configure_file(common/version.h.in common/version.h)

if (NOT ENABLE_WIN32_CONSOLE)
  set(PMP_WIN32_FLAG WIN32)
endif (NOT ENABLE_WIN32_CONSOLE)

add_library(PmpCommon OBJECT ${PMP_COMMON_SOURCES} ${PMP_COMMON_MOCS})
target_link_libraries(PmpCommon Qt6::Core)

add_library(PmpClient OBJECT ${PMP_CLIENT_SOURCES} ${PMP_CLIENT_MOCS})
target_link_libraries(PmpClient Qt6::Core Qt6::Network)

add_library(PmpCmdRemote OBJECT ${PMP_CMD_REMOTE_SOURCES} ${PMP_CMD_REMOTE_MOCS})
target_link_libraries(PmpCmdRemote Qt6::Core Qt6::Network)

add_library(PmpDesktopRemote OBJECT
    ${PMP_DESKTOP_REMOTE_SOURCES} ${PMP_DESKTOP_REMOTE_MOCS}
    ${PMP_DESKTOP_REMOTE_UICS} ${PMP_DESKTOP_REMOTE_QRCS}
)
target_link_libraries(PmpDesktopRemote Qt6::Core Qt6::Gui Qt6::Network Qt6::Widgets)

add_library(PmpServer OBJECT ${PMP_SERVER_SOURCES} ${PMP_SERVER_MOCS})
target_link_libraries(PmpServer Qt6::Core Qt6::Multimedia Qt6::Network Qt6::Sql Qt6::Xml)

set(PMP_HASHTOOL_TARGETNAME PMP-HashTool)
set(PMP_QUICKTEST_TARGETNAME quicktest)
set(PMP_SERVER_TARGETNAME PMP-Server)
set(PMP_CMD_REMOTE_TARGETNAME PMP-Cmd-Remote)
set(PMP_DESKTOP_REMOTE_TARGETNAME PMP-Desktop-Remote)

if (${CMAKE_SYSTEM_NAME} MATCHES "Windows")
    configure_file(tools/hashtool-winres.rc.in tools/hashtool-winres.rc)
    set(PMP_HASHTOOL_WIN32_RESOURCES tools/hashtool-winres.rc)

    configure_file(server/winres.rc.in server/winres.rc)
    set(PMP_SERVER_WIN32_RESOURCES server/winres.rc)

    configure_file(cmd-remote/winres.rc.in cmd-remote/winres.rc)
    set(PMP_CMD_REMOTE_WIN32_RESOURCES cmd-remote/winres.rc)

    configure_file(desktop-remote/winres.rc.in desktop-remote/winres.rc)
    set(PMP_DESKTOP_REMOTE_WIN32_RESOURCES desktop-remote/winres.rc)
endif()

add_executable(${PMP_HASHTOOL_TARGETNAME}
    ${PMP_HASHTOOL_WIN32_RESOURCES}
    tools/hash-main.cpp
)
add_executable(${PMP_QUICKTEST_TARGETNAME}
    tools/quicktest.cpp
)
add_executable(${PMP_SERVER_TARGETNAME}
    ${PMP_SERVER_WIN32_RESOURCES}
    server/server-main.cpp
)
add_executable(${PMP_CMD_REMOTE_TARGETNAME}
    ${PMP_CMD_REMOTE_WIN32_RESOURCES}
    cmd-remote/cmd-remote-main.cpp
)
add_executable(${PMP_DESKTOP_REMOTE_TARGETNAME}
    ${PMP_WIN32_FLAG}
    ${PMP_DESKTOP_REMOTE_WIN32_RESOURCES}
    desktop-remote/desktop-remote-main.cpp
)

target_link_libraries(${PMP_HASHTOOL_TARGETNAME}
    $<TARGET_OBJECTS:PmpCommon>
)
target_link_libraries(${PMP_QUICKTEST_TARGETNAME}
    $<TARGET_OBJECTS:PmpServer>
    $<TARGET_OBJECTS:PmpClient>
    $<TARGET_OBJECTS:PmpCommon>
)
target_link_libraries(${PMP_SERVER_TARGETNAME}
    $<TARGET_OBJECTS:PmpServer>
    $<TARGET_OBJECTS:PmpCommon>
)
target_link_libraries(${PMP_CMD_REMOTE_TARGETNAME}
    $<TARGET_OBJECTS:PmpCmdRemote>
    $<TARGET_OBJECTS:PmpClient>
    $<TARGET_OBJECTS:PmpCommon>
)
target_link_libraries(${PMP_DESKTOP_REMOTE_TARGETNAME}
    $<TARGET_OBJECTS:PmpDesktopRemote>
    $<TARGET_OBJECTS:PmpClient>
    $<TARGET_OBJECTS:PmpCommon>
)

# Qt dependencies for each executable
target_link_libraries(${PMP_HASHTOOL_TARGETNAME}
    Qt6::Core
)
target_link_libraries(${PMP_QUICKTEST_TARGETNAME}
    Qt6::Core
    Qt6::Multimedia
    Qt6::Network
    Qt6::Sql
    Qt6::Xml
)
target_link_libraries(${PMP_SERVER_TARGETNAME}
    Qt6::Core
    Qt6::Multimedia
    Qt6::Network
    Qt6::Sql
    Qt6::Xml
)
target_link_libraries(${PMP_CMD_REMOTE_TARGETNAME}
    Qt6::Core
    Qt6::Network
)
target_link_libraries(${PMP_DESKTOP_REMOTE_TARGETNAME}
    Qt6::Core
    Qt6::Gui
    Qt6::Network
    Qt6::Widgets
)

# Link executables to TagLib
target_link_libraries(${PMP_HASHTOOL_TARGETNAME} ${TAGLIB_LIBRARIES})
target_link_libraries(${PMP_QUICKTEST_TARGETNAME} ${TAGLIB_LIBRARIES})
target_link_libraries(${PMP_SERVER_TARGETNAME} ${TAGLIB_LIBRARIES})
target_link_libraries(${PMP_CMD_REMOTE_TARGETNAME} ${TAGLIB_LIBRARIES})
target_link_libraries(${PMP_DESKTOP_REMOTE_TARGETNAME} ${TAGLIB_LIBRARIES})

# Install executables
install(TARGETS
    ${PMP_SERVER_TARGETNAME}
    ${PMP_CMD_REMOTE_TARGETNAME}
    ${PMP_HASHTOOL_TARGETNAME}
    ${PMP_DESKTOP_REMOTE_TARGETNAME}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
