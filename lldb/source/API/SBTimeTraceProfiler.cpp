//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "lldb/API/SBTimeTraceProfiler.h"
#include "lldb/Utility/Status.h"

#include "lldb/Utility/TimeProfiling.h"

#include "llvm/Support/TimeProfiler.h"

using namespace lldb;
using namespace lldb_private;
using namespace llvm;

SBTimeTraceProfilerEntry::SBTimeTraceProfilerEntry(
    llvm::TimeTraceProfilerEntry *entry)
    : entry(entry) {}

SBTimeTraceScope::SBTimeTraceScope(const char *name)
    : SBTimeTraceScope(name, nullptr) {}

SBTimeTraceScope::SBTimeTraceScope(const char *name, const char *detail)
    : entry(llvm::timeTraceProfilerBegin(name, detail)) {}

SBTimeTraceScope::SBTimeTraceScope(SBTimeTraceScope &&scope) noexcept
    : entry(std::exchange(scope.entry, nullptr)) {}

SBTimeTraceScope &SBTimeTraceScope::operator=(SBTimeTraceScope &&rhs) noexcept {
  if (&rhs != this)
    entry = std::exchange(rhs.entry, nullptr);

  return *this;
}

SBTimeTraceScope::~SBTimeTraceScope() {
  if (entry)
    llvm::timeTraceProfilerEnd(entry);
}

void SBTimeTraceProfiler::Enable(unsigned int granularity,
                                 const char *proc_name) {
  enableTimeTraceProfiling(granularity, proc_name);
}

bool SBTimeTraceProfiler::IsEnabled() { return isTimeTraceProfilingEnabled(); }

SBError SBTimeTraceProfiler::Finish(const char *out_filename) {
  return {Status::FromError(finishTimeTraceProfiling(out_filename))};
}

SBTimeTraceProfilerEntry SBTimeTraceProfiler::Begin(const char *name) {
  return Begin(name, nullptr);
}

SBTimeTraceProfilerEntry SBTimeTraceProfiler::Begin(const char *name,
                                                    const char *detail) {
  return {llvm::timeTraceProfilerBegin(name, detail)};
}

void SBTimeTraceProfiler::End() { llvm::timeTraceProfilerEnd(); }

void SBTimeTraceProfiler::End(SBTimeTraceProfilerEntry entry) {
  llvm::timeTraceProfilerEnd(entry.entry);
}

SBTimeTraceProfiler::SBTimeTraceProfiler() = default;
