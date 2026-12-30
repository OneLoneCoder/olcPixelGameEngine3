#pragma once
#include "core.h"

//! START CUSTOMHEADER
#include "host_iface.h"
#include "vector4d.h"
//! END CUSTOMHEADER

//! START STDHEADER GLOBAL
#include <atomic>
#include <string>
#include <functional>
#include <mutex>
#include <condition_variable>
//! END STDHEADER

//! START DECLARATION
#include <game-activity/native_app_glue/android_native_app_glue.h>
#include <android/log.h>
#include <jni.h>

#define LOGI(...) ((void)__android_log_print(ANDROID_LOG_INFO, "olcPGE3", __VA_ARGS__))
#define LOGW(...) ((void)__android_log_print(ANDROID_LOG_WARN, "olcPGE3", __VA_ARGS__))
#define LOGE(...) ((void)__android_log_print(ANDROID_LOG_ERROR, "olcPGE3", __VA_ARGS__))
#define LOGD(...) ((void)__android_log_print(ANDROID_LOG_DEBUG, "olcPGE3", __VA_ARGS__))
#define LOGF(...) ((void)__android_log_print(ANDROID_LOG_FATAL, "olcPGE3", __VA_ARGS__))

// We allow users to create a normal main function for android apps
extern int main(int argc, char** argv);

namespace olc::host
{
    using AndroidApp = struct android_app;
    class Host_Android : public olc::host::Host
    {
    public:
        Host_Android();

        bool AddWindowFrame(olc::Window* pWindow, const olc::vi2d& vWindowPos, const olc::vi2d& vWindowSize, const bool bFullScreen) override;
        bool CloseWindowFrame(olc::Window* pWindow) override;
        bool UpdateWindowFrameTitle(olc::Window* pWindow) override;
        bool SyncWithDesktopComposite() override;
        std::vector<void*> GetHostWindowDescriptor(olc::Window* pWindow) override;
        olc::KeyboardLayout GetKeyboardLayout() const override;

        // Called at very start of application
        bool OnApplicationStart(olc::PixelGameEngine* pPrimary) override;
        // Called to start the host - this may mean different things on different hosts
        // It MUST block until system is requested to exit
        bool StartSystem() override;
        // Called to stop the host, and shutdown all resources
        bool StopSystem() override;
        // Called at start of system event loop
        bool OnSystemThreadStart() override;
        // Called to perform primary window update
        bool OnSystemTick() override;
        // Called at end of system event loop
        bool OnSystemThreadEnd() override;
        // Called at very end of application
        bool OnApplicationEnd() override;

        // Force the mouse position in pixels relative to window
        bool SetMousePosition(olc::Window* pWindow, const olc::vi2d& vPos) override;
        // Show or hide mouse cursor for given window
        bool SetMouseVisible(olc::Window* pWindow, const bool bVisible) override;
        // Set a window to fullscreen or not fullscreen
        bool SetFullScreen(olc::Window* pWindow, const bool bFullScreen) override;

        void OnAppCmd(AndroidApp* app, int32_t cmd);

        void ProcessInputEvents();
        void OnMotionEvent(const GameActivityMotionEvent* event);
        void OnKeyEvent(const GameActivityKeyEvent* event);

        bool IsInitialized() const { return initialized.load(); }

        void ShowKeyboard(bool bShow);

        // TODO: file loading support (temporary)
        std::vector<uint8_t> OpenFile(const std::string& sFileName);
        std::string OpenTextFile(const std::string& sFileName);

        // TODO: helpers to get screen size (temporary)
        static olc::vi2d GetDisplaySize();
        static olc::vi2d GetScreenSize(const olc::vi2d& vPixelSize);
        static olc::vi4d GetSafeAreaPixels();
        static olc::vi4d GetSafeArea();

        static AndroidApp* androidApp;
    protected:
        olc::Window* pgeWindow = nullptr;
        std::atomic<bool> initialized{false}, systemActive{false};

        std::mutex lifecycleMutex;
        std::condition_variable lifecycleCV;
        bool hasWindow = false;
        bool surfaceReleased = false;
        bool surfaceRecreatePending = false;

        bool shiftOn = false;

        void handleMouse(size_t pointerIndex, int32_t actionMasked, const GameActivityMotionEvent* event);
        void handleStylus(size_t pointerIndex, int32_t actionMasked, const GameActivityMotionEvent* event);
        void handleFinger(size_t pointerIndex, int32_t actionMasked, const GameActivityMotionEvent* event);

        void PollEvents(
            const std::function<bool()>& funcContinue,
            bool bBlocking = false
        );
    };

    class JNI
    {
    public:
        static void Init(AndroidApp* app);
        static void Detach();

        static JNIEnv* GetEnv();
        static JavaVM* GetJVM() { return jvm; }

    private:
        static JavaVM* jvm;
    };

    class JNIScope
    {
    public:
        JNIScope();
        ~JNIScope();

        JNIScope(const JNIScope&) = delete;
        JNIScope& operator=(const JNIScope&) = delete;

        JNIEnv* Env() const { return env; }
    private:
        JNIEnv* env = nullptr;
        bool attachedByScope = false;
    };

    class JNIObject
    {
    public:
        JNIObject() = default;
        JNIObject(jobject obj);

        ~JNIObject();

        JNIObject(const JNIObject&) = delete;
        JNIObject& operator=(const JNIObject&) = delete;

        JNIObject(JNIObject&& other) noexcept;

        JNIObject& operator=(JNIObject&& other) noexcept;

        jobject Get() const { return obj; }
        jobject operator *() const { return obj; }
        operator bool() const { return obj != nullptr; }

        template <typename R, typename... Args>
        R Call(
            const std::string& methodName,
            const std::string& methodSig,
            Args&&... args
        )
        {
            auto defaultReturn = []() -> R {
                if constexpr (!std::is_same_v<R, void>) return R{};
            };
            
            if (!obj) return defaultReturn();

            JNIEnv* env = JNI::GetEnv();

            jclass objClass = env->GetObjectClass(obj);
            if (!objClass) return defaultReturn();

            jmethodID methodID = env->GetMethodID(
                objClass,
                methodName.c_str(),
                methodSig.c_str()
            );
            env->DeleteLocalRef(objClass);

            if (!methodID)
            {
                if (env->ExceptionCheck())
                {
                    env->ExceptionDescribe();
                    env->ExceptionClear();
                }
                return defaultReturn();
            }
            
            if constexpr (std::is_same_v<R, void>)
            {
                env->CallVoidMethod(obj, methodID, std::forward<Args>(args)...);
                if (env->ExceptionCheck())
                {
                    env->ExceptionDescribe();
                    env->ExceptionClear();
                }
                return;
            }
            else
            {
                R result{};
                
                if constexpr (std::is_same_v<R, jint>)
                {
                    result = env->CallIntMethod(obj, methodID,  std::forward<Args>(args)...);
                }
                else if constexpr (std::is_same_v<R, jboolean>)
                {
                    result = env->CallBooleanMethod(obj, methodID,  std::forward<Args>(args)...);
                }
                else if constexpr (std::is_same_v<R, jbyte>)
                {
                    result = env->CallByteMethod(obj, methodID,  std::forward<Args>(args)...);
                }
                else if constexpr (std::is_same_v<R, jchar>)
                {
                    result = env->CallCharMethod(obj, methodID,  std::forward<Args>(args)...);
                }
                else if constexpr (std::is_same_v<R, jshort>)
                {
                    result = env->CallShortMethod(obj, methodID,  std::forward<Args>(args)...);
                }
                else if constexpr (std::is_same_v<R, jlong>)
                {
                    result = env->CallLongMethod(obj, methodID,  std::forward<Args>(args)...);
                }
                else if constexpr (std::is_same_v<R, jfloat>)
                {
                    result = env->CallFloatMethod(obj, methodID,  std::forward<Args>(args)...);
                }
                else if constexpr (std::is_same_v<R, jdouble>)
                {
                    result = env->CallDoubleMethod(obj, methodID,  std::forward<Args>(args)...);
                }
                else if constexpr (std::is_same_v<R, jobject> || std::is_same_v<R, JNIObject>)
                {
                    jobject callResult = env->CallObjectMethod(obj, methodID, std::forward<Args>(args)...);
                    if (env->ExceptionCheck())
                    {
                        env->ExceptionDescribe();
                        env->ExceptionClear();
                        return {};
                    }
                    if constexpr (std::is_same_v<R, jobject>)
                    {
                        result = callResult;
                    }
                    else // JNIObject
                    {
                        result = JNIObject(callResult);
                        if (callResult) env->DeleteLocalRef(callResult);
                    }
                }
                else
                {
                    static_assert(sizeof(R) == 0, "Unsupported return type in JNIObject::Call");
                }
                
                if (env->ExceptionCheck())
                {
                    env->ExceptionDescribe();
                    env->ExceptionClear();
                    return {};
                }
                return result;
            }
        }

    private:
        jobject obj = nullptr;
    };

    class JNIString
    {
    public:
        JNIString(const std::string& str)
        {
            JNIEnv* env = JNI::GetEnv();
            jstring local = env->NewStringUTF(str.c_str());
            if (local)
            {
                jstr = static_cast<jstring>(env->NewGlobalRef(local));
                env->DeleteLocalRef(local);
            }
        }

        JNIString(jstring jstr)
        {
            if (!jstr) return;
            this->jstr = static_cast<jstring>(JNI::GetEnv()->NewGlobalRef(jstr));
        }

        ~JNIString()
        {
            if (jstr)
            {
                JNI::GetEnv()->DeleteGlobalRef(jstr);
            }
            jstr = nullptr;
        }

        operator std::string() const
        {
            if (!jstr) return {};
            
            JNIEnv* env = JNI::GetEnv();
            
            const char* chars = env->GetStringUTFChars(jstr, nullptr);
            if (!chars) return {};

            std::string result(chars);
            env->ReleaseStringUTFChars(jstr, chars);
            return result;
        }

        jstring operator*() const
        {
            return jstr;
        }

        // non-copyable
        JNIString(const JNIString&) = delete;
        JNIString& operator=(const JNIString&) = delete;

    private:
        jstring jstr = nullptr;
    };

}
//! END DECLARATION
