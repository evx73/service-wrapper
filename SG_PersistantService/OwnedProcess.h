#pragma once
#include <windows.h>

// Owns a child and its dedicated job. Adopt only a newly created suspended child.
// Resume consumes the primary thread handle after successful adoption.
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

    // Start the adopted child only after job assignment. Consumes the thread handle.
    bool Resume(HANDLE thread)
    {
        if (!thread || thread == INVALID_HANDLE_VALUE) return false;
        if (!process_)
        {
            CloseHandle(thread);
            SetLastError(ERROR_INVALID_HANDLE);
            return false;
        }
        const DWORD result = ResumeThread(thread);
        const DWORD error = GetLastError();
        CloseHandle(thread);
        if (result == static_cast<DWORD>(-1))
        {
            Reset();
            SetLastError(error);
            return false;
        }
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
