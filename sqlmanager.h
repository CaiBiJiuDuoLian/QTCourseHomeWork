#ifndef SQLMANAGER_H
#define SQLMANAGER_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDateTime>
#include <QDebug>

class SqlManager : public QObject
{
    Q_OBJECT
public:
    // 单例模式（全局唯一数据库连接，避免重复连接）
    static SqlManager* getInstance();
    // 检查数据库连接是否成功
    bool isConnected() const;

    // -------------------------- 图书相关操作 --------------------------
    // 添加图书（名称、作者、库存）
    bool addBook(const QString& name, const QString& author, int stock);
    // 删除图书（按图书ID）
    bool deleteBook(int bookId);
    // 更新图书信息
    bool updateBook(int bookId, const QString& name, const QString& author, int stock);
    // 查询所有图书（返回QSqlQuery，用于Model绑定）
    QSqlQuery queryAllBooks();

    // -------------------------- 读者相关操作 --------------------------
    bool addReader(const QString& name, const QString& phone);
    bool deleteReader(int readerId);
    bool updateReader(int readerId, const QString& name, const QString& phone);
    QSqlQuery queryAllReaders();

    // -------------------------- 借阅相关操作 --------------------------
    // 借阅图书（读者ID、图书ID、借阅期限：默认30天）
    bool borrowBook(int readerId, int bookId, int days = 30);
    // 归还图书（按借阅记录ID）
    bool returnBook(int recordId);
    // 查询所有借阅记录
    QSqlQuery queryAllBorrowRecords();
    // 查询逾期未还的借阅记录
    QSqlQuery queryOverdueRecords();

private:
    explicit SqlManager(QObject *parent = nullptr);
    ~SqlManager();

    QSqlDatabase m_db;  // 数据库连接对象
    static SqlManager* m_instance;  // 单例实例
};

#endif // SQLMANAGER_H
