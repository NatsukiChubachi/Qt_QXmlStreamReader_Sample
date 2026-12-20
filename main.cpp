/**
 * @file: main.cpp
 * @note: メインプログラム
 */

/**
 * インクルード各種
 */
#include <QCoreApplication>
#include <QFile>
#include <QXmlStreamReader>
#include <QDebug>

#include <QGuiApplication>
#include <QQmlApplicationEngine>


/**
 * @brief 書籍情報構造体
 */
struct Book
{
    QString id;
    QString title;
    QString author;
    QString price;
    QString currency;
};

// book要素の解析
/**
 * @brief book要素の解析
 * @param xml 現在解析中のQXmlStreamReaderインスタンス
 * @param book データ格納するBook構造体
 * @return 解析に成功したか否か
 */
bool readBook(QXmlStreamReader &xml, Book &book)
{
    // book要素の属性を取得
    book.id = xml.attributes().value("id").toString();

    while (xml.readNextStartElement()) {

        if (xml.name() == "title") {
            book.title = xml.readElementText();

        } else if (xml.name() == "author") {
            book.author = xml.readElementText();

        } else if (xml.name() == "price") {

            // price要素の属性を取得
            book.currency =
                xml.attributes().value("currency").toString();

            // price要素のテキストを取得
            book.price = xml.readElementText();

        } else {
            // 未対応の要素は読み飛ばす
            xml.skipCurrentElement();
        }
    }

    return !xml.hasError();
}

/**
 * @brief library要素の解析
 * @param xml 解析可能なQXmlStreamReaderインスタンス
 * @return 解析に成功したか否か
 */
bool readLibrary(QXmlStreamReader &xml)
{
    while (xml.readNextStartElement()) {

        if (xml.name() == "book") {

            Book book;

            if (!readBook(xml, book)) {
                return false;
            }

            // 取得した書籍情報を出力
            qDebug() << "ID:" << book.id;
            qDebug() << "Title:" << book.title;
            qDebug() << "Author:" << book.author;
            qDebug() << "Price:" << book.price;
            qDebug() << "Currency:" << book.currency;
            qDebug() << "--------------------";

        } else {
            // 未対応の要素は読み飛ばす
            xml.skipCurrentElement();
        }
    }

    return !xml.hasError();
}

/**
 * @brief メイン関数
 * @param argc
 * @param argv
 * @return
 */
int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    // QGuiApplication初期化
    // 今回はXML解析のみ行うのでload()は呼び出さない
    QQmlApplicationEngine engine;
    const QUrl url(QStringLiteral("qrc:/Qt_QXmlStreamReader_Sample/main.qml"));
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreated,
        &app,
        [url](QObject *obj, const QUrl &objUrl) {
            if (!obj && url == objUrl)
                QCoreApplication::exit(-1);
        },
        Qt::QueuedConnection);
    // engine.load(url);

    // XMLファイルの読み込み
    QFile file("books.xml");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Failed to open XML file:"
                   << file.errorString();
        return -1;
    }

    QXmlStreamReader xml(&file);

    // ルート要素を取得
    if (!xml.readNextStartElement() || xml.name() != "library") {

        qWarning() << "Invalid XML root element";
        return -1;
    }

    // XML解析
    if (!readLibrary(xml)) {
        qWarning() << "XML Error:"
                   << xml.errorString();
        qWarning() << "Line:"
                   << xml.lineNumber()
                   << "Column:"
                   << xml.columnNumber();
        return -1;
    }

    file.close();

    return app.exec();
}

