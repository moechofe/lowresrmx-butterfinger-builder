#include <jni.h>
#include "all.h"

extern struct Runner runner;

JNIEXPORT void JNICALL
Java_com_moechofe_bottle_MyActivity_nativeSetKeyboardEnabled(JNIEnv *env, jclass clazz, jboolean enabled) {
	core_setKeyboardEnabled(runner.core, enabled ? 1 : 0);
}

JNIEXPORT void JNICALL
Java_com_moechofe_bottle_MyActivity_nativeSetKeyboardHeight(JNIEnv *env, jclass clazz, jint height) {
	core_setKeyboardHeight(runner.core, (int)height);
}

JNIEXPORT jint JNICALL
Java_com_moechofe_bottle_MyActivity_nativeMachinePeek(JNIEnv *env, jclass clazz, jint address) {
	// The core is only allocated once runner_init() has run on the SDL thread.
	if (!runner.core) return -1;
	return (jint)machine_peek(runner.core, (int)address);
}

JNIEXPORT jboolean JNICALL
Java_com_moechofe_bottle_MyActivity_nativeMachinePoke(JNIEnv *env, jclass clazz, jint address, jint value) {
	if (!runner.core) return JNI_FALSE;
	// machine_poke() already masks the value to a byte.
	return machine_poke(runner.core, (int)address, (int)value) ? JNI_TRUE : JNI_FALSE;
}
