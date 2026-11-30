#pragma once
#include "jobs.h"
#include <QProcess>
#include <QTemporaryDir>
#include <QSet>
#include <QMap>
#include <memory>
#include <atomic>

class Runner : public QObject {
    Q_OBJECT
public:
    explicit Runner(JobModel *model, QObject *parent = nullptr);
    ~Runner() override;
    bool busy() const { return m_busy; }
    int completedCount() const { return m_completedCount; }
    void start();
    void cancel();
signals:
    void busyChanged(bool busy);
    void log(const QString &line);
    void checkpoint();
private:
    void next();
    void execute(const QString &program, const QStringList &arguments, bool probe = false);
    void consume(bool final = false);
    void complete(bool success, const QString &message);
    void convert();
    void convertDownloadedAudio();
    void closeProcessTree();
    bool prepareProcessTemporaryDirectory();
    void publishDownloads(const QStringList &requested = {}, bool finalBatch = true);
    void queueSpotifySong(const QString &line);
    void copyNextSpotifySong();
    JobModel *m_model;
    QProcess *m_process = nullptr;
    int m_row = -1;
    int m_completedCount = 0;
    bool m_busy = false, m_cancelled = false, m_probe = false;
    bool m_temporaryFailure = false;
    bool m_encodingDownload = false;
    int m_downloadIndex = 0;
    QString m_encodedDownload;
    QByteArray m_buffer, m_probeData;
    double m_duration = 0;
    QString m_output, m_staged;
    QStringList m_downloadFiles;
    QString m_spotifyMetadata, m_spotifyErrors;
    QString m_spotifyLogRecord;
    QString m_spotifyRecordError;
    QStringList m_spotifyCopyQueue;
    QSet<QString> m_spotifyQueued;
    QMap<QString, QString> m_publishedDownloads;
    bool m_spotifyCopyActive = false, m_spotifyFinishPending = false;
    bool m_spotifyFinalSuccess = false;
    QString m_spotifyFinalMessage, m_publicationError;
    std::unique_ptr<QTemporaryDir> m_runtimeTemp;
    std::unique_ptr<QTemporaryDir> m_downloadTemp;
    void *m_processTree = nullptr;
    std::shared_ptr<std::atomic_bool> m_copyCancelled;
};
