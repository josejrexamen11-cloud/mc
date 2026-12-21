package com.example.voxelsandbox

import android.app.Activity
import android.opengl.GLSurfaceView
import android.os.Bundle
import android.view.MotionEvent
import android.view.View
import android.widget.FrameLayout
import android.widget.TextView
import kotlin.math.max

class MainActivity : Activity() {
    private lateinit var surface: GameSurface

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        window.decorView.systemUiVisibility = (
            View.SYSTEM_UI_FLAG_FULLSCREEN or
                View.SYSTEM_UI_FLAG_HIDE_NAVIGATION or
                View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY or
                View.SYSTEM_UI_FLAG_LAYOUT_STABLE
            )

        val root = FrameLayout(this)
        surface = GameSurface(this)
        root.addView(surface)

        val status = TextView(this).apply {
            text = "VOXEL SANDBOX  •  Milestone 1"
            textSize = 13f
            setTextColor(0xffffffff.toInt())
            setPadding(18, 12, 18, 12)
            setBackgroundColor(0x66000000)
        }
        root.addView(status, FrameLayout.LayoutParams(
            FrameLayout.LayoutParams.WRAP_CONTENT,
            FrameLayout.LayoutParams.WRAP_CONTENT
        ))
        setContentView(root)
    }

    override fun onPause() {
        super.onPause()
        surface.onPause()
    }

    override fun onResume() {
        super.onResume()
        surface.onResume()
    }

    private class GameSurface(activity: MainActivity) : GLSurfaceView(activity) {
        private val gameRenderer = NativeRenderer()
        private var previousX = 0f
        private var previousY = 0f

        init {
            setEGLContextClientVersion(3)
            preserveEGLContextOnPause = true
            setRenderer(gameRenderer)
            renderMode = RENDERMODE_CONTINUOUSLY
        }

        override fun onTouchEvent(event: MotionEvent): Boolean {
            when (event.actionMasked) {
                MotionEvent.ACTION_DOWN -> {
                    previousX = event.x
                    previousY = event.y
                    return true
                }
                MotionEvent.ACTION_MOVE -> {
                    val dx = event.x - previousX
                    val dy = event.y - previousY
                    previousX = event.x
                    previousY = event.y
                    queueEvent { NativeBridge.look(dx, dy) }
                    return true
                }
                MotionEvent.ACTION_UP -> {
                    performClick()
                    return true
                }
            }
            return true
        }

        override fun performClick(): Boolean {
            super.performClick()
            return true
        }
    }

    private class NativeRenderer : GLSurfaceView.Renderer {
        override fun onSurfaceCreated(
            gl: javax.microedition.khronos.opengles.GL10?,
            config: javax.microedition.khronos.egl.EGLConfig?
        ) = NativeBridge.create()

        override fun onSurfaceChanged(
            gl: javax.microedition.khronos.opengles.GL10?,
            width: Int,
            height: Int
        ) = NativeBridge.resize(width, max(1, height))

        override fun onDrawFrame(gl: javax.microedition.khronos.opengles.GL10?) = NativeBridge.render()
    }
}

private object NativeBridge {
    init { System.loadLibrary("voxel_engine") }
    external fun create()
    external fun resize(width: Int, height: Int)
    external fun render()
    external fun look(dx: Float, dy: Float)
}
