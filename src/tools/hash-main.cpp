/*
    Copyright (C) 2011-2026, Kevin André <hyperquantum@gmail.com>

    This file is part of PMP (Party Music Player).

    PMP is free software: you can redistribute it and/or modify it under the
    terms of the GNU General Public License as published by the Free Software
    Foundation, either version 3 of the License, or (at your option) any later
    version.

    PMP is distributed in the hope that it will be useful, but WITHOUT ANY
    WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
    FOR A PARTICULAR PURPOSE.  See the GNU General Public License for more
    details.

    You should have received a copy of the GNU General Public License along
    with PMP.  If not, see <http://www.gnu.org/licenses/>.
*/

#include "common/fileanalyzer.h"
#include "common/logging.h"
#include "common/util.h"
#include "common/version.h"

#include <QCoreApplication>
#include <QCryptographicHash>
#include <QFile>
#include <QFileInfo>
#include <QTextStream>

using namespace PMP;

static const char * const briefUsageTextTemplate = R""""(
usage:
  {{PROGRAMNAME}} --help|--version
  {{PROGRAMNAME}} <file>
)"""";

static const char * const versionTextTemplate = R""""(
{{PROGRAMNAMEVERSIONBUILD}}
{{COPYRIGHT}}
This is free software; see the source for copying conditions.  There is NO
warranty; not even for MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
)"""";

void printVersion(QTextStream& out)
{
    const auto programNameVersionBuild =
        QString(VCS_REVISION_LONG).isEmpty()
            ? QString("Party Music Player %1")
                  .arg(PMP_VERSION_DISPLAY)
            : QString("Party Music Player %1 build %2 (%3)")
                  .arg(PMP_VERSION_DISPLAY,
                       VCS_REVISION_LONG,
                       VCS_BRANCH);

    QString versionText = versionTextTemplate;
    versionText = versionText.trimmed();
    versionText.replace("{{PROGRAMNAMEVERSIONBUILD}}", programNameVersionBuild);
    versionText.replace("{{COPYRIGHT}}", Util::getCopyrightLine(true));

    out << versionText << Qt::endl;
}

void printUsage(QString templateText, QTextStream& out)
{
    auto programName = QFileInfo(QCoreApplication::applicationFilePath()).fileName();

    QString usageText = templateText;
    usageText = usageText.trimmed();
    usageText.replace("{{PROGRAMNAME}}", programName);

    out << usageText << Qt::endl;
}

void printBriefUsage(QTextStream& out)
{
    printUsage(briefUsageTextTemplate, out);
}

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    QCoreApplication::setApplicationName("Party Music Player - Hash tool");
    QCoreApplication::setApplicationVersion(PMP_VERSION_DISPLAY);
    QCoreApplication::setOrganizationName(PMP_ORGANIZATION_NAME);
    QCoreApplication::setOrganizationDomain(PMP_ORGANIZATION_DOMAIN);

    /* set up logging */
    Logging::enableTextFileOnlyLogging();
    Logging::setFilenameTag("HT");

    QTextStream out(stdout);
    QTextStream err(stderr);

    auto arguments = QCoreApplication::arguments();
    /* arguments[0] is the name of the program, throw that away */
    arguments = arguments.mid(1);

    if (arguments.size() < 1)
    {
        err << "No arguments specified." << Qt::endl;
        printBriefUsage(err);
        return 0;
    }

    auto firstArgument = arguments[0];
    if (firstArgument == "--help")
    {
        printBriefUsage(out);
        return 0;
    }
    else if (firstArgument == "--version")
    {
        printVersion(out);
        return 0;
    }

    QString fileName = firstArgument;
    QFileInfo fileInfo(fileName);

    if (!fileInfo.exists() || !fileInfo.isFile())
    {
        err << "File not found." << Qt::endl;
        return 0;
    }

    if (!FileAnalyzer::isExtensionSupported(fileInfo.suffix(), true))
    {
        err << "Files with extension \"" << fileInfo.suffix() << "\" are not supported."
            << Qt::endl;
        return 1;
    }

    bool isExperimentalFileFormat =
        !FileAnalyzer::isExtensionSupported(fileInfo.suffix(), false);

    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly))
    {
        err << "Could not open a file with that name." << "\n";
        return 1;
    }

    QByteArray fileContents = file.readAll();

    QCryptographicHash md5_hasher(QCryptographicHash::Md5);
    md5_hasher.addData(fileContents);

    QCryptographicHash sha1_hasher(QCryptographicHash::Sha1);
    sha1_hasher.addData(fileContents);

    out << "   file name: " << fileName << Qt::endl;
    out << "   file size: " << fileContents.length() << Qt::endl;
    out << "    MD5 Hash: " << md5_hasher.result().toHex() << Qt::endl;
    out << "   SHA1 Hash: " << sha1_hasher.result().toHex() << Qt::endl;

    if (isExperimentalFileFormat)
    {
        out << "NOTICE: support for analyzing this file format is EXPERIMENTAL"
            << Qt::endl;
    }

    FileAnalyzer analyzer(fileContents, fileInfo.suffix());
    analyzer.analyze();

    if (!analyzer.analysisDone())
    {
        err << "Something went wrong when analyzing the file!" << Qt::endl;
        return 1;
    }

    FileHash finalHash = analyzer.hash();
    FileHash legacyHash = analyzer.legacyHash();

    out << "       title: " << analyzer.tagData().title() << Qt::endl;
    out << "      artist: " << analyzer.tagData().artist() << Qt::endl;
    out << "       album: " << analyzer.tagData().album() << Qt::endl;
    out << "album artist: " << analyzer.tagData().albumArtist() << Qt::endl;
    out << "     comment: " << analyzer.tagData().comment() << Qt::endl;

    out << "  track hash: " << finalHash.toString() << Qt::endl;

    if (!legacyHash.isNull())
    {
        out << " legacy hash: " << legacyHash.toString() << Qt::endl;
    }

    return 0;
}
