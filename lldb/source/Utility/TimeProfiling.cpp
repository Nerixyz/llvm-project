//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include <lldb/Utility/TimeProfiling.h>

#include <llvm/Support/TimeProfiler.h>

#include <atomic>

namespace lldb_private {

static std::atomic<unsigned> g_trace_granularity{0};

ProfilingThreadPool::ProfilingThreadPool(llvm::ThreadPoolStrategy strategy)
    : llvm::DefaultThreadPool(strategy) {}

void ProfilingThreadPool::onWorkerStart(int internal_id) {
  unsigned granularity = g_trace_granularity.load();
  if (granularity > 0)
    llvm::timeTraceProfilerInitialize(
        granularity, llvm::formatv("llvm-worker-{0}", internal_id).str());
}

void ProfilingThreadPool::onWorkerStop(int internal_id) {
  if (isTimeTraceProfilingEnabled())
    llvm::timeTraceProfilerFinishThread();
}

bool isTimeTraceProfilingEnabled() { return g_trace_granularity.load() > 0; }

void enableTimeTraceProfiling(unsigned granularity, llvm::StringRef proc_name) {
  assert(granularity > 0);
  unsigned old = 0;
  bool success = g_trace_granularity.compare_exchange_strong(old, granularity);
  if (!success) {
    assert(false && "enableTimeTraceProfiling must only be called once");
    return;
  }

  llvm::timeTraceProfilerInitialize(granularity, proc_name);
}

llvm::Error finishTimeTraceProfiling(llvm::StringRef out_filename) {
  if (!llvm::timeTraceProfilerEnabled())
    return llvm::Error::success();

  llvm::Error ec = llvm::timeTraceProfilerWrite(out_filename, "-");
  if (!ec)
    llvm::timeTraceProfilerCleanup();
  return ec;
}

} // namespace lldb_private
