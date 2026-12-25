#pragma once
#include <windows.h>

// Owns a child and its dedicated job. Adopt only a newly created suspended child.
// The caller retains the primary thread handle and resumes it after successful adoption.
class OwnedProcess
{
    HANDLE job_ = nullptr;
    HANDLE process_ = nullptr;
public:
    OwnedProcess() = default;
    OwnedProcess(const OwnedProcess&) = delete;
    OwnedProcess& operator=(const OwnedProcess&) = delete;
    ~OwnedProcess() { Reset(); }

    HANDLE Process() const { return process_; }

    // Takes ownership of child on entry, including on failure.
    bool AdoptSuspended(HANDLE child)
    {
        if (!child || child == INVALID_HANDLE_VALUE) return false;
        Reset();
        HANDLE job = CreateJobObjectW(nullptr, nullptr);
        JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits = {};
        limits.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
        if (!job || !SetInformationJobObject(job, JobObjectExtendedLimitInformation,
                &limits, sizeof(limits)) || !AssignProcessToJobObject(job, child))
        {
            const DWORD error = GetLastError();
            TerminateProcess(child, ERROR_PROCESS_ABORTED);
            CloseHandle(child);
            if (job) CloseHandle(job);
            SetLastError(error);
            return false;
        }
        job_ = job;
        process_ = child;
        return true;
    }

    void Reset()
    {
        if (job_) CloseHandle(job_);
        if (process_) CloseHandle(process_);
        job_ = nullptr;
        process_ = nullptr;
    }
};
