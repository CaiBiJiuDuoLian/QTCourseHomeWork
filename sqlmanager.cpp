#include "sqlManager.h"

SqlManager* SqlManager::m_instance = nullptr;

// 单例初始化
SqlManager *SqlManager::getInstance()
{
    if (m_instance == nullptr) {
        m_instance = new SqlManager();
    }
    return m_instance;
}

// 构造函数：初始化数据库连接、创建表
SqlManager::SqlManager(QObject *parent) : QObject(parent)
{
    // 1. 加载SQLite驱动

    // 按照这个格式进行  QString aFile = "C:\\Users\\cd050\\Desktop\\Lab4a.db";
    //database.setDatabaseName(aFile);


    m_db = QSqlDatabase::addDatabase("QSQLITE");
    // 2. 设置数据库文件路径（当前程序运行目录下的 book_system.db）
    m_db.setDatabaseName("C:\\Users\\cd050\\Desktop\\QTHomeWork\\CourseHomework\\book_system.db");
    // 3. 打开数据库
    if (!m_db.open()) {
        qDebug() << "数据库连接失败：" << m_db.lastError().text();
        return;
    }

    // // 4. 创建3张表（如果不存在）
    // QSqlQuery query;

    // // 图书表：books
    // QString createBookTable = R"(
    //     CREATE TABLE IF NOT EXISTS books (
    //         book_id INTEGER PRIMARY KEY AUTOINCREMENT,
    //         name TEXT NOT NULL,
    //         author TEXT NOT NULL,
    //         stock INTEGER NOT NULL DEFAULT 1
    //     )
    // )";
    // if (!query.exec(createBookTable)) {
    //     qDebug() << "创建图书表失败：" << query.lastError().text();
    // }

    // // 读者表：readers
    // QString createReaderTable = R"(
    //     CREATE TABLE IF NOT EXISTS readers (
    //         reader_id INTEGER PRIMARY KEY AUTOINCREMENT,
    //         name TEXT NOT NULL,
    //         phone TEXT
    //     )
    // )";
    // if (!query.exec(createReaderTable)) {
    //     qDebug() << "创建读者表失败：" << query.lastError().text();
    // }

    // // 借阅记录表：borrow_records
    // QString createBorrowTable = R"(
    //     CREATE TABLE IF NOT EXISTS borrow_records (
    //         record_id INTEGER PRIMARY KEY AUTOINCREMENT,
    //         book_id INTEGER NOT NULL,
    //         reader_id INTEGER NOT NULL,
    //         borrow_time DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    //         due_time DATETIME NOT NULL,
    //         is_returned INTEGER NOT NULL DEFAULT 0,
    //         FOREIGN KEY(book_id) REFERENCES books(book_id),
    //         FOREIGN KEY(reader_id) REFERENCES readers(reader_id)
    //     )
    // )";
    // if (!query.exec(createBorrowTable)) {
    //     qDebug() << "创建借阅表失败：" << query.lastError().text();
    // }
}

SqlManager::~SqlManager()
{
    // 关闭数据库连接
    if (m_db.isOpen()) {
        m_db.close();
    }
}

// 检查数据库连接状态
bool SqlManager::isConnected() const
{
    return m_db.isOpen();
}

// -------------------------- 图书操作实现 --------------------------
bool SqlManager::addBook(const QString &name, const QString &author, int stock)
{
    QSqlQuery query;
    query.prepare("INSERT INTO books (name, author, stock) VALUES (?, ?, ?)");
    query.addBindValue(name);
    query.addBindValue(author);
    query.addBindValue(stock);
    return query.exec();
}

bool SqlManager::deleteBook(int bookId)
{
    QSqlQuery query;
    query.prepare("DELETE FROM books WHERE book_id = ?");
    query.addBindValue(bookId);
    return query.exec();
}

bool SqlManager::updateBook(int bookId, const QString &name, const QString &author, int stock)
{
    QSqlQuery query;
    query.prepare("UPDATE books SET name = ?, author = ?, stock = ? WHERE book_id = ?");
    query.addBindValue(name);
    query.addBindValue(author);
    query.addBindValue(stock);
    query.addBindValue(bookId);
    return query.exec();
}

QSqlQuery SqlManager::queryAllBooks()
{
    QSqlQuery query("SELECT * FROM books");
    return query;
}

// -------------------------- 读者操作实现 --------------------------
bool SqlManager::addReader(const QString &name, const QString &phone)
{
    QSqlQuery query;
    query.prepare("INSERT INTO readers (name, phone) VALUES (?, ?)");
    query.addBindValue(name);
    query.addBindValue(phone);
    return query.exec();
}

bool SqlManager::deleteReader(int readerId)
{
    QSqlQuery query;
    query.prepare("DELETE FROM readers WHERE reader_id = ?");
    query.addBindValue(readerId);
    return query.exec();
}

bool SqlManager::updateReader(int readerId, const QString &name, const QString &phone)
{
    QSqlQuery query;
    query.prepare("UPDATE readers SET name = ?, phone = ? WHERE reader_id = ?");
    query.addBindValue(name);
    query.addBindValue(phone);
    query.addBindValue(readerId);
    return query.exec();
}

QSqlQuery SqlManager::queryAllReaders()
{
    QSqlQuery query("SELECT * FROM readers");
    return query;
}

// -------------------------- 借阅操作实现 --------------------------
bool SqlManager::borrowBook(int readerId, int bookId, int days)
{
    // 1. 检查图书库存是否充足
    QSqlQuery query;
    query.prepare("SELECT stock FROM books WHERE book_id = ?");
    query.addBindValue(bookId);
    if (!query.exec() || !query.next()) {
        qDebug() << "图书不存在：" << bookId;
        return false;
    }
    int stock = query.value(0).toInt();
    if (stock <= 0) {
        qDebug() << "图书库存不足：" << bookId;
        return false;
    }

    // 2. 计算归还期限（当前时间 + days 天）
    QDateTime borrowTime = QDateTime::currentDateTime();
    QDateTime dueTime = borrowTime.addDays(days);

    // 3. 插入借阅记录
    query.prepare(R"(
        INSERT INTO borrow_records (book_id, reader_id, borrow_time, due_time)
        VALUES (?, ?, ?, ?)
    )");
    query.addBindValue(bookId);
    query.addBindValue(readerId);
    query.addBindValue(borrowTime.toString("yyyy-MM-dd HH:mm:ss"));
    query.addBindValue(dueTime.toString("yyyy-MM-dd HH:mm:ss"));
    if (!query.exec()) {
        qDebug() << "借阅失败：" << query.lastError().text();
        return false;
    }

    // 4. 扣减图书库存
    query.prepare("UPDATE books SET stock = stock - 1 WHERE book_id = ?");
    query.addBindValue(bookId);
    return query.exec();
}

bool SqlManager::returnBook(int recordId)
{
    // 1. 检查借阅记录是否存在，且未归还
    QSqlQuery query;
    query.prepare(R"(
        SELECT book_id FROM borrow_records
        WHERE record_id = ? AND is_returned = 0
    )");
    query.addBindValue(recordId);
    if (!query.exec() || !query.next()) {
        qDebug() << "借阅记录不存在或已归还：" << recordId;
        return false;
    }
    int bookId = query.value(0).toInt();

    // 2. 更新借阅记录为“已归还”
    query.prepare("UPDATE borrow_records SET is_returned = 1 WHERE record_id = ?");
    query.addBindValue(recordId);
    if (!query.exec()) {
        qDebug() << "归还失败：" << query.lastError().text();
        return false;
    }

    // 3. 恢复图书库存
    query.prepare("UPDATE books SET stock = stock + 1 WHERE book_id = ?");
    query.addBindValue(bookId);
    return query.exec();
}

QSqlQuery SqlManager::queryAllBorrowRecords()
{
    QSqlQuery query(R"(
        SELECT br.record_id, b.name, r.name, br.borrow_time, br.due_time, br.is_returned
        FROM borrow_records br
        JOIN books b ON br.book_id = b.book_id
        JOIN readers r ON br.reader_id = r.reader_id
        ORDER BY br.borrow_time DESC
    )");
    return query;
}

// 查询逾期未还记录（当前时间 > 归还期限 且 未归还）
QSqlQuery SqlManager::queryOverdueRecords()
{
    QSqlQuery query(R"(
        SELECT br.record_id, b.name, r.name, br.due_time
        FROM borrow_records br
        JOIN books b ON br.book_id = b.book_id
        JOIN readers r ON br.reader_id = r.reader_id
        WHERE br.is_returned = 0 AND br.due_time < datetime('now')
    )");
    return query;
}
