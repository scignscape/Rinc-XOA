
//           Copyright Nathaniel Christen 2026.
//  Distributed under the Boost Software License, Version 1.0.
//     (See accompanying file LICENSE_1_0.txt or copy at
//           http://www.boost.org/LICENSE_1_0.txt)

#include <QFile>


#include <QRegularExpression>

#include <QDir>
#include <QDebug>

#include <cstdlib>

#include "qynviper-chasmvm/vm-interpreter.h"

#include "otns.h"

USING_OTNS(ChasmVM)




#include <QApplication>
#include <QPdfDocument>
#include <QPdfView>
#include <QCommandLineParser>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QCoreApplication::setOrganizationName("MyCompany");
    QCoreApplication::setApplicationName("PdfViewer");
    QCoreApplication::setApplicationVersion("1.0");

    QCommandLineParser parser;
    parser.setApplicationDescription("A simple Qt PDF viewer");
    parser.addHelpOption();
    parser.addVersionOption();
    parser.addPositionalArgument("file", "The PDF file to open.");
    parser.process(app);

    // Create the PDF document
    QPdfDocument *document = new QPdfDocument(&app);

    if (!parser.positionalArguments().isEmpty()) {
        document->load(parser.positionalArguments().first());
    }

    // Create the PDF view widget
    QPdfView *view = new QPdfView();
    view->setDocument(document);
    view->resize(800, 600);
    view->show();

    return app.exec();
}







//int main(int argc, char *argv[])
//{
// qDebug() << argv[0];


// QString vm_file_path = DEFAULT_VM_FOLDER "/t1.4lr";

// VM_Interpreter vin;
// vin.load_file(vm_file_path);
// vin.parse();
// vin.run();

// return 0;
//}

