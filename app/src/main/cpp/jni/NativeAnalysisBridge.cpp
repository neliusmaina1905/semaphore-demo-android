#include <jni.h>
#include <string>
#include "semaphore_native/analysis.hpp"

extern "C" JNIEXPORT jstring JNICALL
Java_com_semaphoreci_demo_nativebridge_NativeAnalysisBridge_analyzeBundleNative(
    JNIEnv* env, jobject /* this */, jbyteArray payload) {
  if (payload == nullptr) {
    std::string empty = semaphore::native::analyze_bundle_text("");
    return env->NewStringUTF(empty.c_str());
  }
  jsize len = env->GetArrayLength(payload);
  std::string input;
  input.resize(static_cast<std::size_t>(len));
  if (len > 0) {
    env->GetByteArrayRegion(payload, 0, len, reinterpret_cast<jbyte*>(&input[0]));
  }
  std::string output = semaphore::native::analyze_bundle_text(input);
  return env->NewStringUTF(output.c_str());
}
