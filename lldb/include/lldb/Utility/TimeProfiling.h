//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLDB_UTILITY_TIMEPROFILING_H
#define LLDB_UTILITY_TIMEPROFILING_H

#include <llvm/ADT/StringRef.h>

#include <llvm/Support/Error.h>
#include <llvm/Support/ThreadPool.h>

namespace lldb_private {

class ProfilingThreadPool : public llvm::DefaultThreadPool {
public:
  ProfilingThreadPool(llvm::ThreadPoolStrategy strategy);

protected:
  void onWorkerStart(int internal_id) override;
  void onWorkerStop(int internal_id) override;
};

bool isTimeTraceProfilingEnabled();
void enableTimeTraceProfiling(unsigned granularity, llvm::StringRef proc_name);
llvm::Error finishTimeTraceProfiling(llvm::StringRef out_filename);

} // namespace lldb_private

#endif // LLDB_UTILITY_TIMEPROFILING_H
