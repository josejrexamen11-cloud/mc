#include <jni.h>
#include "engine/renderer.hpp"

extern "C" JNIEXPORT void JNICALL
Java_com_example_voxelsandbox_NativeBridge_create(JNIEnv*, jobject) {
    voxel::rendererCreate();
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_voxelsandbox_NativeBridge_resize(JNIEnv*, jobject, jint width, jint height) {
    voxel::rendererResize(width, height);
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_voxelsandbox_NativeBridge_render(JNIEnv*, jobject) {
    voxel::rendererDraw();
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_voxelsandbox_NativeBridge_look(JNIEnv*, jobject, jfloat dx, jfloat dy) {
    voxel::rendererLook(dx, dy);
}
