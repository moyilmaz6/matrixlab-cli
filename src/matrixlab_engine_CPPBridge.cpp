#include "matrixlab_engine_CPPBridge.h"
#include "JNIWrap.hpp"

JNIEXPORT jstring JNICALL Java_matrixlab_engine_CPPBridge_math
  (JNIEnv* env, jobject /* this */, jstring input)
{

  // This is how you create a string from Java input
  const char* c_input = env->GetStringUTFChars(input, nullptr);
  std::string input_str = c_input;
  env->ReleaseStringUTFChars(input, c_input);

  // This calls wrapper C++ function
  std::string output = cppEngine(input_str);

  // This returns a Java string
  return env->NewStringUTF(output.c_str());
}


