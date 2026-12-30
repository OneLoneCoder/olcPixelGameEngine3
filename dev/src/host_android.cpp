#include "host_android.h"

//! START IMPLEMENTATION
#include <android/input.h>
#include <android/asset_manager.h>
#include <android/native_window.h>
#include <game-activity/GameActivityEvents.h>
#include <game-activity/native_app_glue/android_native_app_glue.h>

namespace olc::host
{
    constexpr size_t ANDROID_KEY_MAX = 163;


    struct KeyEntry
    {
        olc::Key key;
        bool shiftOn;
    };

    static const std::array<KeyEntry, ANDROID_KEY_MAX> AndroidKeyMap = [] {
        std::array<KeyEntry, ANDROID_KEY_MAX> map{};
        map.fill({Key::NONE, false});

        // Letters
        map[AKEYCODE_A] = {Key::A, false};
        map[AKEYCODE_B] = {Key::B, false};
        map[AKEYCODE_C] = {Key::C, false};
        map[AKEYCODE_D] = {Key::D, false};
        map[AKEYCODE_E] = {Key::E, false};
        map[AKEYCODE_F] = {Key::F, false};
        map[AKEYCODE_G] = {Key::G, false};
        map[AKEYCODE_H] = {Key::H, false};
        map[AKEYCODE_I] = {Key::I, false};
        map[AKEYCODE_J] = {Key::J, false};
        map[AKEYCODE_K] = {Key::K, false};
        map[AKEYCODE_L] = {Key::L, false};
        map[AKEYCODE_M] = {Key::M, false};
        map[AKEYCODE_N] = {Key::N, false};
        map[AKEYCODE_O] = {Key::O, false};
        map[AKEYCODE_P] = {Key::P, false};
        map[AKEYCODE_Q] = {Key::Q, false};
        map[AKEYCODE_R] = {Key::R, false};
        map[AKEYCODE_S] = {Key::S, false};
        map[AKEYCODE_T] = {Key::T, false};
        map[AKEYCODE_U] = {Key::U, false};
        map[AKEYCODE_V] = {Key::V, false};
        map[AKEYCODE_W] = {Key::W, false};
        map[AKEYCODE_X] = {Key::X, false};
        map[AKEYCODE_Y] = {Key::Y, false};
        map[AKEYCODE_Z] = {Key::Z, false};

        // Numbers
        map[AKEYCODE_0] = {Key::K0, false};
        map[AKEYCODE_1] = {Key::K1, false};
        map[AKEYCODE_2] = {Key::K2, false};
        map[AKEYCODE_3] = {Key::K3, false};
        map[AKEYCODE_4] = {Key::K4, false};
        map[AKEYCODE_5] = {Key::K5, false};
        map[AKEYCODE_6] = {Key::K6, false};
        map[AKEYCODE_7] = {Key::K7, false};
        map[AKEYCODE_8] = {Key::K8, false};
        map[AKEYCODE_9] = {Key::K9, false};

        // Numpad
        map[AKEYCODE_NUMPAD_0] = {Key::NP0, false};
        map[AKEYCODE_NUMPAD_1] = {Key::NP1, false};
        map[AKEYCODE_NUMPAD_2] = {Key::NP2, false};
        map[AKEYCODE_NUMPAD_3] = {Key::NP3, false};
        map[AKEYCODE_NUMPAD_4] = {Key::NP4, false};
        map[AKEYCODE_NUMPAD_5] = {Key::NP5, false};
        map[AKEYCODE_NUMPAD_6] = {Key::NP6, false};
        map[AKEYCODE_NUMPAD_7] = {Key::NP7, false};
        map[AKEYCODE_NUMPAD_8] = {Key::NP8, false};
        map[AKEYCODE_NUMPAD_9] = {Key::NP9, false};
        map[AKEYCODE_NUMPAD_ADD] = {Key::NP_ADD, false};
        map[AKEYCODE_NUMPAD_SUBTRACT] = {Key::NP_SUB, false};
        map[AKEYCODE_NUMPAD_MULTIPLY] = {Key::NP_MUL, false};
        map[AKEYCODE_NUMPAD_DIVIDE] = {Key::NP_DIV, false};
        map[AKEYCODE_NUMPAD_DOT] = {Key::NP_DECIMAL, false};

        // Function keys
        map[AKEYCODE_F1] = {Key::F1, false};
        map[AKEYCODE_F2] = {Key::F2, false};
        map[AKEYCODE_F3] = {Key::F3, false};
        map[AKEYCODE_F4] = {Key::F4, false};
        map[AKEYCODE_F5] = {Key::F5, false};
        map[AKEYCODE_F6] = {Key::F6, false};
        map[AKEYCODE_F7] = {Key::F7, false};
        map[AKEYCODE_F8] = {Key::F8, false};
        map[AKEYCODE_F9] = {Key::F9, false};
        map[AKEYCODE_F10] = {Key::F10, false};
        map[AKEYCODE_F11] = {Key::F11, false};
        map[AKEYCODE_F12] = {Key::F12, false};

        // Arrows
        map[AKEYCODE_DPAD_UP] = {Key::UP, false};
        map[AKEYCODE_DPAD_DOWN] = {Key::DOWN, false};
        map[AKEYCODE_DPAD_LEFT] = {Key::LEFT, false};
        map[AKEYCODE_DPAD_RIGHT] = {Key::RIGHT, false};

        // Common keys
        map[AKEYCODE_SPACE] = {Key::SPACE, false};
        map[AKEYCODE_TAB] = {Key::TAB, false};
        map[AKEYCODE_ENTER] = {Key::ENTER, false};
        map[AKEYCODE_ESCAPE] = {Key::ESCAPE, false};
        map[AKEYCODE_DEL] = {Key::BACK, false};
        map[AKEYCODE_FORWARD_DEL] = {Key::DEL, false};

        // Modifiers
        map[AKEYCODE_SHIFT_LEFT] = {Key::SHIFT, false};
        map[AKEYCODE_SHIFT_RIGHT] = {Key::SHIFT, false};
        map[AKEYCODE_CTRL_LEFT] = {Key::CTRL, false};
        map[AKEYCODE_CTRL_RIGHT] = {Key::CTRL, false};
        map[AKEYCODE_CAPS_LOCK] = {Key::CAPS_LOCK, false};

        // OEM-style punctuation
        map[AKEYCODE_SEMICOLON] = {Key::OEM_1, false};
        map[AKEYCODE_SLASH] = {Key::OEM_2, false};
        map[AKEYCODE_GRAVE] = {Key::OEM_7, false};
        map[AKEYCODE_LEFT_BRACKET] = {Key::OEM_4, false};
        map[AKEYCODE_BACKSLASH] = {Key::OEM_5, false};
        map[AKEYCODE_RIGHT_BRACKET] = {Key::OEM_6, false};
        map[AKEYCODE_APOSTROPHE] = {Key::OEM_3, false};
        map[AKEYCODE_EQUALS] = {Key::EQUALS, false};
        map[AKEYCODE_COMMA] = {Key::COMMA, false};
        map[AKEYCODE_MINUS] = {Key::MINUS, false};
        map[AKEYCODE_PERIOD] = {Key::PERIOD, false};
        map[AKEYCODE_PLUS] = {Key::EQUALS, true};
        map[AKEYCODE_AT] = {Key::K2, true};
        map[AKEYCODE_POUND] = {Key::K3, true};
        map[AKEYCODE_STAR] = {Key::NP_MUL, false};

        return map;
    }();

    AndroidApp* Host_Android::androidApp = nullptr;
    JavaVM* JNI::jvm = nullptr;

    static void Android_onAppCmd(struct android_app* app, int32_t cmd)
    {
        auto host = reinterpret_cast<olc::host::Host_Android*>(app->userData);
        host->OnAppCmd(app, cmd);
    }

    static bool Android_keyEventFilter(const GameActivityKeyEvent* event)
    {
        switch (event->keyCode)
        {
            case AKEYCODE_POWER:
            case AKEYCODE_VOLUME_UP:
            case AKEYCODE_VOLUME_DOWN:
                return false;
            default:
                return true;
        }
    }

    bool Host_Android::StartSystem()
    {
        pPrimaryPGE->OnPreContextStart();

        PollEvents(
            [this]() {
                return !initialized.load();
            },
            true
        );

        if (androidApp->destroyRequested)
        {
            return false;
        }

        systemActive = true;

        std::thread threadSys([this]() {
            if (!OnSystemThreadStart())
            {
                StopSystem();
                return;
            }

            while (systemActive.load())
            {
                if (!OnSystemTick())
                {
                    StopSystem();
                }
            }

            if (!this->OnSystemThreadEnd())
            {
                return;
            }
        });

        PollEvents(
            [this]() {
                return systemActive.load() && !androidApp->destroyRequested;
            },
            true
        );

        StopSystem();
        if (threadSys.joinable())
        {
            threadSys.join();
        }

        return pPrimaryPGE->OnPostContextEnd();
    }

    bool Host_Android::StopSystem()
    {
        {
            std::lock_guard<std::mutex> lock(lifecycleMutex);
            systemActive = false;
        }
        lifecycleCV.notify_all();
        if (androidApp && androidApp->looper)
        {
            ALooper_wake(androidApp->looper);
        }
        return true;
    }

    bool Host_Android::OnSystemThreadStart()
    {
        return pPrimaryPGE->OnContextStart();
    }

    bool Host_Android::OnSystemTick()
    {
        {
            std::unique_lock<std::mutex> lock(lifecycleMutex);
            if (!hasWindow)
            {
                if (!surfaceReleased)
                {
                    if (pPrimaryPGE && pPrimaryPGE->gpu)
                    {
                        lock.unlock();
                        pPrimaryPGE->gpu->RetargetDevice({nullptr});
                        lock.lock();
                    }
                    surfaceReleased = true;
                    lifecycleCV.notify_all();
                }

                lifecycleCV.wait(lock, [this]() {
                    return hasWindow || !systemActive.load();
                });

                if (!systemActive.load()) return false;
            }

            if (surfaceRecreatePending)
            {
                ANativeWindow* window = androidApp ? androidApp->window : nullptr;
                surfaceRecreatePending = false;
                surfaceReleased = false;
                lock.unlock();

                if (!window || !pPrimaryPGE || !pPrimaryPGE->gpu ||
                    !pPrimaryPGE->gpu->RetargetDevice({ reinterpret_cast<void*>(window) }))
                {
                    LOGE("Failed to recreate EGL surface on resume");
                    return false;
                }

                // Prevent a large fElapsedTime spike after returning from background
                pPrimaryPGE->timeFrame2 = std::chrono::steady_clock::now();
            }
        }

        ProcessInputEvents();
        return pPrimaryPGE->OnContextTick();
    }

    bool Host_Android::OnSystemThreadEnd()
    {
        return pPrimaryPGE->OnContextEnd();
    }

    bool Host_Android::OnApplicationStart(olc::PixelGameEngine* pPrimary)
    {
        pPrimaryPGE = pPrimary;
        return true;
    }

    bool Host_Android::OnApplicationEnd()
    {
        return true;
    }

    void Host_Android::OnAppCmd(struct android_app *app, int32_t cmd)
    {
        auto host = reinterpret_cast<olc::host::Host_Android*>(app->userData);
        if (!host->pgeWindow) return;

        auto fnUpdateWindowSize = [host, app]() {
            if (app->window)
            {
                const int32_t w = ANativeWindow_getWidth(app->window);
                const int32_t h = ANativeWindow_getHeight(app->window);
                host->pgeWindow->olc_OnWindowSize({ w, h });
                LOGD("Window size updated: %dx%d", w, h);
            }
        };

        switch (cmd) {
            case APP_CMD_WINDOW_RESIZED:
            case APP_CMD_CONTENT_RECT_CHANGED:
            case APP_CMD_WINDOW_INSETS_CHANGED:
                fnUpdateWindowSize();
                break;
            case APP_CMD_INIT_WINDOW:
                if (app->window) {
                    fnUpdateWindowSize();
                    {
                        std::lock_guard<std::mutex> lock(host->lifecycleMutex);
                        host->hasWindow = true;
                        if (host->initialized.load())
                        {
                            host->surfaceRecreatePending = true;
                        }
                        host->initialized = true;
                    }
                    host->lifecycleCV.notify_all();
                    LOGD("APP_CMD_INIT_WINDOW received with Window");
                }
                break;
            case APP_CMD_TERM_WINDOW: {
                std::unique_lock<std::mutex> lock(host->lifecycleMutex);
                host->hasWindow = false;
                host->surfaceRecreatePending = false;
                if (host->systemActive.load())
                {
                    host->lifecycleCV.wait(lock, [host]() {
                        return host->surfaceReleased || !host->systemActive.load();
                    });
                }
                else
                {
                    host->initialized = false;
                }
                LOGD("APP_CMD_TERM_WINDOW received");
            } break;
            case APP_CMD_GAINED_FOCUS: {
                LOGD("APP_CMD_GAINED_FOCUS received");
                host->pgeWindow->olc_OnFocus(true);
            } break;
            case APP_CMD_LOST_FOCUS: {
                LOGD("APP_CMD_LOST_FOCUS received");
                host->pgeWindow->olc_OnFocus(false);
            } break;
            case APP_CMD_DESTROY: {
                LOGD("APP_CMD_DESTROY received");
                host->pgeWindow->olc_OnWindowClose();
                host->StopSystem();
            } break;
            default: break;
        }
    }

    bool Host_Android::AddWindowFrame(olc::Window *pWindow, const vi2d &vWindowPos,
                                      const vi2d &vWindowSize, const bool bFullScreen)
    {
        pgeWindow = pWindow;
        return true;
    }

    bool Host_Android::CloseWindowFrame(olc::Window *pWindow)
    {
        return true;
    }

    bool Host_Android::UpdateWindowFrameTitle(olc::Window *pWindow)
    {
        return true;
    }

    std::vector<void*> Host_Android::GetHostWindowDescriptor(olc::Window *pWindow)
    {
        return { reinterpret_cast<void*>(androidApp->window) };
    }

    bool Host_Android::SyncWithDesktopComposite()
    {
        return true;
    }

    olc::KeyboardLayout Host_Android::GetKeyboardLayout() const
    {
        JNIScope jniScope;

        JNIObject activity(androidApp->activity->javaGameActivity);

        auto param = JNIString("input_method");
        JNIObject imm = activity.Call<JNIObject>(
            "getSystemService",
            "(Ljava/lang/String;)Ljava/lang/Object;",
            *param
        );

        std::string result = "";

        if (*imm) {
            JNIObject subType = imm.Call<JNIObject>(
                "getCurrentInputMethodSubtype",
                "()Landroid/view/inputmethod/InputMethodSubtype;"
            );
            if (*subType) {
                JNIObject localeStr = subType.Call<JNIObject>(
                    "getLocale",
                    "()Ljava/lang/String;"
                );
                
                if (*localeStr) {
                    JNIString localeStrObj(static_cast<jstring>(*localeStr));
                    result = localeStrObj;
                }
            }
        }

        auto underscorePos = result.find('_');
        std::string countryCodePos = (underscorePos != std::string::npos)
                                     ? result.substr(underscorePos + 1)
                                     : result;
        if (countryCodePos.find("US") != std::string::npos)
        {
            return olc::KeyboardLayout::QWERTY_US;
        }
        else if (countryCodePos.find("UK") != std::string::npos ||
                   countryCodePos.find("GB") != std::string::npos)
        {
            return olc::KeyboardLayout::QWERTY_UK;
        }
        else if (countryCodePos.find("DE") != std::string::npos)
        {
            return olc::KeyboardLayout::QWERTZ;
        }
        else if (countryCodePos.find("FR") != std::string::npos)
        {
            return olc::KeyboardLayout::AZERTY;
        }

#ifdef PGE_SPELL_CORRECTLY
        return olc::KeyboardLayout::QWERTY_UK;
#else
        return olc::KeyboardLayout::QWERTY_US;
#endif
    }

    void Host_Android::ShowKeyboard(bool bShow)
    {
        if (bShow)
            GameActivity_showSoftInput(androidApp->activity, 0);
        else
            GameActivity_hideSoftInput(androidApp->activity, 0);
    }

    Host_Android::Host_Android()
    {
        androidApp->onAppCmd = Android_onAppCmd;
        androidApp->userData = this;
        android_app_set_motion_event_filter(androidApp, nullptr);
        android_app_set_key_event_filter(androidApp, Android_keyEventFilter);

        GameActivityPointerAxes_enableAxis(AMOTION_EVENT_AXIS_PRESSURE);
        GameActivityPointerAxes_enableAxis(AMOTION_EVENT_AXIS_SIZE);
        GameActivityPointerAxes_enableAxis(AMOTION_EVENT_AXIS_TOOL_MAJOR);
        GameActivityPointerAxes_enableAxis(AMOTION_EVENT_AXIS_TOOL_MINOR);
        GameActivityPointerAxes_enableAxis(AMOTION_EVENT_AXIS_ORIENTATION);
        GameActivityPointerAxes_enableAxis(AMOTION_EVENT_AXIS_TILT);
        GameActivityPointerAxes_enableAxis(AMOTION_EVENT_AXIS_VSCROLL);
    }

    void JNI::Init(AndroidApp *app)
    {
        jvm = app->activity->vm;
    }

    void JNI::Detach()
    {
        jvm->DetachCurrentThread();
    }

    JNIEnv* JNI::GetEnv()
    {
        JNIEnv* env = nullptr;
        if (jvm->GetEnv(reinterpret_cast<void**>(&env), JNI_VERSION_1_6) != JNI_OK)
        {
            jvm->AttachCurrentThread(&env, nullptr);
        }
        return env;
    }

    JNIObject::JNIObject(jobject obj)
    {
        if (!obj) return;
        this->obj = JNI::GetEnv()->NewGlobalRef(obj);
    }

    JNIObject::~JNIObject()
    {
        if (obj)
        {
            JNI::GetEnv()->DeleteGlobalRef(obj);
        }
        obj = nullptr;
    }

    JNIObject::JNIObject(JNIObject&& other) noexcept
    {
        obj = other.obj;
        other.obj = nullptr;
    }

    JNIObject &JNIObject::operator=(JNIObject&& other) noexcept
    {
        if (this != &other) {
            if (obj) JNI::GetEnv()->DeleteGlobalRef(obj);
            obj = other.obj;
            other.obj = nullptr;
        }
        return *this;
    }

    std::vector<uint8_t> Host_Android::OpenFile(const std::string &sFileName)
    {
        AAsset* asset = AAssetManager_open(
            androidApp->activity->assetManager,
            sFileName.c_str(),
            AASSET_MODE_STREAMING
        );
        if (!asset) {
            return {};
        }

        off_t size = AAsset_getLength(asset);
        std::vector<uint8_t> buffer(size);
        AAsset_read(asset, buffer.data(), size);
        AAsset_close(asset);

        return buffer;
    }

    std::string Host_Android::OpenTextFile(const std::string &sFileName)
    {
        AAsset* asset = AAssetManager_open(
            androidApp->activity->assetManager,
            sFileName.c_str(),
            AASSET_MODE_STREAMING
        );
        if (!asset) {
            return {};
        }

        off_t size = AAsset_getLength(asset);
        std::string content(size, '\0');
        AAsset_read(asset, content.data(), size);
        AAsset_close(asset);

        return content;
    }

    olc::vi2d Host_Android::GetDisplaySize()
    {
        if (!androidApp) return { 0, 0 };

        if (androidApp->window)
        {
            return {
                ANativeWindow_getWidth(androidApp->window),
                ANativeWindow_getHeight(androidApp->window)
            };
        }

        if (!androidApp->activity || !androidApp->activity->javaGameActivity)
            return { 0, 0 };

        JNIScope jniScope;
        JNIObject activity(androidApp->activity->javaGameActivity);
        if (!activity) return { 0, 0 };

        JNIObject wm = activity.Call<JNIObject>(
            "getWindowManager",
            "()Landroid/view/WindowManager;"
        );
        if (!wm) return { 0, 0 };

        JNIObject metrics = wm.Call<JNIObject>(
            "getCurrentWindowMetrics",
            "()Landroid/view/WindowMetrics;"
        );
        if (!metrics) return { 0, 0 };

        JNIObject bounds = metrics.Call<JNIObject>(
            "getBounds",
            "()Landroid/graphics/Rect;"
        );
        if (!bounds) return { 0, 0 };

        const jint w = bounds.Call<jint>("width", "()I");
        const jint h = bounds.Call<jint>("height", "()I");
        return { w, h };
    }

    olc::vi2d Host_Android::GetScreenSize(const olc::vi2d& vPixelSize)
    {
        const olc::vi2d vDisplaySize = GetDisplaySize();
        if (vDisplaySize.x <= 0 || vDisplaySize.y <= 0)
            return { 256, 240 };

        const olc::vi2d vPS = vPixelSize.max({ 1, 1 });
        return (vDisplaySize / vPS).max({ 1, 1 });
    }

    olc::vi4d Host_Android::GetSafeAreaPixels()
    {
        const olc::vi2d vDisplay = GetDisplaySize();
        if (vDisplay.x <= 0 || vDisplay.y <= 0)
            return { 0, 0, 0, 0 };

        if (!androidApp || !androidApp->activity)
            return { 0, 0, vDisplay.x, vDisplay.y };

        ARect cutout{ 0, 0, 0, 0 };
        ARect sysBars{ 0, 0, 0, 0 };
        ARect waterfall{ 0, 0, 0, 0 };

        GameActivity_getWindowInsets(androidApp->activity, GAMECOMMON_INSETS_TYPE_DISPLAY_CUTOUT, &cutout);
        GameActivity_getWindowInsets(androidApp->activity, GAMECOMMON_INSETS_TYPE_SYSTEM_BARS, &sysBars);
        GameActivity_getWindowInsets(androidApp->activity, GAMECOMMON_INSETS_TYPE_WATERFALL, &waterfall);

        const int32_t left   = std::max({ 0, cutout.left,   sysBars.left,   waterfall.left   });
        const int32_t top    = std::max({ 0, cutout.top,    sysBars.top,    waterfall.top    });
        const int32_t right  = std::max({ 0, cutout.right,  sysBars.right,  waterfall.right  });
        const int32_t bottom = std::max({ 0, cutout.bottom, sysBars.bottom, waterfall.bottom });

        const int32_t safeW = std::max(0, vDisplay.x - left - right);
        const int32_t safeH = std::max(0, vDisplay.y - top - bottom);

        return { left, top, safeW, safeH };
    }

    olc::vi4d Host_Android::GetSafeArea()
    {
        const olc::vi4d phys = GetSafeAreaPixels();
        auto* host = androidApp ? reinterpret_cast<Host_Android*>(androidApp->userData) : nullptr;
        if (!host || !host->pPrimaryPGE)
            return phys;

        const olc::vi2d vScreen = host->pPrimaryPGE->ScreenSize();
        const olc::vi2d vWin = GetDisplaySize();
        if (vScreen.x <= 0 || vScreen.y <= 0 || vWin.x <= 0 || vWin.y <= 0)
            return { 0, 0, vScreen.x, vScreen.y };

        olc::vi2d vViewPos = { 0, 0 };
        olc::vi2d vViewSize = vWin;
        if (host->pPrimaryPGE->config.bRetainAspectRatio)
        {
            const float fAspect = float(vScreen.x) / float(vScreen.y);
            vViewSize.x = vWin.x;
            vViewSize.y = static_cast<int32_t>(float(vViewSize.x) / fAspect);
            if (vViewSize.y > vWin.y)
            {
                vViewSize.y = vWin.y;
                vViewSize.x = static_cast<int32_t>(float(vViewSize.y) * fAspect);
            }
            vViewPos = (vWin - vViewSize) / 2;
        }

        if (vViewSize.x <= 0 || vViewSize.y <= 0)
            return { 0, 0, vScreen.x, vScreen.y };

        const float scaleX = float(vScreen.x) / float(vViewSize.x);
        const float scaleY = float(vScreen.y) / float(vViewSize.y);

        const int32_t pgeLeft   = std::clamp(static_cast<int32_t>(std::ceil((phys.x - vViewPos.x) * scaleX)), 0, vScreen.x);
        const int32_t pgeTop    = std::clamp(static_cast<int32_t>(std::ceil((phys.y - vViewPos.y) * scaleY)), 0, vScreen.y);
        const int32_t pgeRight  = std::clamp(static_cast<int32_t>(std::floor((phys.x + phys.z - vViewPos.x) * scaleX)), pgeLeft, vScreen.x);
        const int32_t pgeBottom = std::clamp(static_cast<int32_t>(std::floor((phys.y + phys.w - vViewPos.y) * scaleY)), pgeTop, vScreen.y);

        return { pgeLeft, pgeTop, pgeRight - pgeLeft, pgeBottom - pgeTop };
    }

    void Host_Android::handleMouse(size_t pointerIndex, int32_t actionMasked, const GameActivityMotionEvent* event)
    {
        const GameActivityPointerAxes& ptr = event->pointers[pointerIndex];

        auto fnMapButton = [](int32_t mask) -> int32_t {
            if (mask & AMOTION_EVENT_BUTTON_PRIMARY) return 0;
            if (mask & AMOTION_EVENT_BUTTON_SECONDARY) return 1;
            if (mask & AMOTION_EVENT_BUTTON_TERTIARY) return 2;
            if (mask & AMOTION_EVENT_BUTTON_BACK) return 3;
            if (mask & AMOTION_EVENT_BUTTON_FORWARD) return 4;
            return -1;
        };

        pgeWindow->olc_OnMouseMove({
            static_cast<int32_t>(GameActivityPointerAxes_getX(&ptr)),
            static_cast<int32_t>(GameActivityPointerAxes_getY(&ptr)),
        });

        switch (actionMasked) {
            case AMOTION_EVENT_ACTION_DOWN:
            case AMOTION_EVENT_ACTION_POINTER_DOWN:
            case AMOTION_EVENT_ACTION_BUTTON_PRESS:
                {
                    int32_t btn = fnMapButton(event->actionButton ? event->actionButton : event->buttonState);
                    if (btn >= 0) {
                        pgeWindow->olc_OnMouseButton(static_cast<uint8_t>(btn), true);
                    }
                }
                break;
            case AMOTION_EVENT_ACTION_UP:
            case AMOTION_EVENT_ACTION_POINTER_UP:
            case AMOTION_EVENT_ACTION_BUTTON_RELEASE:
                {
                    int32_t btn = fnMapButton(event->actionButton ? event->actionButton : event->buttonState);
                    if (btn >= 0) {
                        pgeWindow->olc_OnMouseButton(static_cast<uint8_t>(btn), false);
                    }
                }
                break;
            case AMOTION_EVENT_ACTION_SCROLL:
                {
                    float vScroll = GameActivityPointerAxes_getAxisValue(&ptr, AMOTION_EVENT_AXIS_VSCROLL);
                    if (vScroll != 0.0f) {
                        pgeWindow->olc_OnMouseWheel(static_cast<int32_t>(vScroll * 120.0f));
                    }
                }
                break;
            default:
                break;
        }
    }

    void Host_Android::handleStylus(size_t pointerIndex, int32_t actionMasked, const GameActivityMotionEvent* event)
    {
        const GameActivityPointerAxes& ptr = event->pointers[pointerIndex];
        const uint32_t touchId = static_cast<uint32_t>(ptr.id);

        float pressure = GameActivityPointerAxes_getPressure(&ptr);
        pressure = std::clamp(pressure, 0.0f, 1.0f); // It can exceed 1.0f on some devices
        
        float ellipseX = GameActivityPointerAxes_getToolMajor(&ptr);
        float ellipseY = GameActivityPointerAxes_getToolMinor(&ptr);

        // radians, 0 = vertical, positive = clockwise tilt in the plane of the screen
        float orientation = GameActivityPointerAxes_getOrientation(&ptr);

        // angle of the stylus away from perpendicular to the screen, radians, 0 = straight up
        float axisTilt = GameActivityPointerAxes_getAxisValue(&ptr, AMOTION_EVENT_AXIS_TILT);

        switch (actionMasked) {
            case AMOTION_EVENT_ACTION_DOWN:
            case AMOTION_EVENT_ACTION_POINTER_DOWN:
                pgeWindow->olc_OnTouch(
                    touchId,
                    {
                        GameActivityPointerAxes_getX(&ptr),
                        GameActivityPointerAxes_getY(&ptr)
                    },
                    true,
                    false,
                    { ellipseX, ellipseY },
                    true,
                    pressure,
                    orientation,
                    { axisTilt, axisTilt }
                );
                break;
            case AMOTION_EVENT_ACTION_CANCEL:
            case AMOTION_EVENT_ACTION_UP:
            case AMOTION_EVENT_ACTION_POINTER_UP:
                pgeWindow->olc_OnTouch(
                    touchId,
                    {
                        GameActivityPointerAxes_getX(&ptr),
                        GameActivityPointerAxes_getY(&ptr)
                    },
                    false,
                    true,
                    { ellipseX, ellipseY },
                    true,
                    pressure,
                    orientation,
                    { axisTilt, axisTilt }
                );
                break;
            case AMOTION_EVENT_ACTION_MOVE:
                pgeWindow->olc_OnTouch(
                    touchId,
                    {
                        GameActivityPointerAxes_getX(&ptr),
                        GameActivityPointerAxes_getY(&ptr)
                    },
                    false,
                    false,
                    { ellipseX, ellipseY },
                    true,
                    pressure,
                    orientation,
                    { axisTilt, axisTilt }
                );
                break;
            default:
                break;
        }
    }

    void Host_Android::handleFinger(size_t pointerIndex, int32_t actionMasked, const GameActivityMotionEvent* event)
    {
        const GameActivityPointerAxes& ptr = event->pointers[pointerIndex];
        const uint32_t touchId = static_cast<uint32_t>(ptr.id);

        float size = GameActivityPointerAxes_getSize(&ptr);
        float pressure = GameActivityPointerAxes_getPressure(&ptr);
        pressure = std::clamp(pressure, 0.0f, 1.0f); // It can exceed 1.0f on some devices

        switch (actionMasked) {
            case AMOTION_EVENT_ACTION_DOWN:
            case AMOTION_EVENT_ACTION_POINTER_DOWN:
                pgeWindow->olc_OnTouch(
                    touchId,
                    {
                        GameActivityPointerAxes_getX(&ptr),
                        GameActivityPointerAxes_getY(&ptr)
                    },
                    true,
                    false,
                    { size, size },
                    false,
                    pressure
                );
                break;
            case AMOTION_EVENT_ACTION_CANCEL:
            case AMOTION_EVENT_ACTION_UP:
            case AMOTION_EVENT_ACTION_POINTER_UP:
                pgeWindow->olc_OnTouch(
                    touchId,
                    {
                        GameActivityPointerAxes_getX(&ptr),
                        GameActivityPointerAxes_getY(&ptr)
                    },
                    false,
                    true,
                    { size, size },
                    false,
                    pressure
                );
                break;
            case AMOTION_EVENT_ACTION_MOVE:
                pgeWindow->olc_OnTouch(
                    touchId,
                    {
                        GameActivityPointerAxes_getX(&ptr),
                        GameActivityPointerAxes_getY(&ptr)
                    },
                    false,
                    false,
                    { size, size },
                    false,
                    pressure
                );
                break;
            default:
                break;
        }
    }

    void Host_Android::PollEvents(const std::function<bool()> &funcContinue, bool bBlocking)
    {
        while (funcContinue()) {
            int events;
            struct android_poll_source* source;

            const int timeOut = bBlocking ? -1 : 0;
            const int ident = ALooper_pollOnce(timeOut, nullptr, &events, (void**)&source);
            
            if (ident >= 0) {
                if (source) {
                    source->process(androidApp, source);
                }
            } else if (!bBlocking) {
                break;
            }
        }
    }

    bool Host_Android::SetMousePosition(olc::Window *pWindow, const olc::vi2d &vPos)
    {
        return false;
    }

    bool Host_Android::SetMouseVisible(olc::Window *pWindow, const bool bVisible)
    {
        return false;
    }
    
    bool Host_Android::SetFullScreen(olc::Window *pWindow, const bool bFullScreen)
    {
        olc_IgnoreUnused(pWindow);
        if (!androidApp || !androidApp->activity || !androidApp->activity->javaGameActivity)
            return false;

        JNIScope jniScope;
        JNIObject activity(androidApp->activity->javaGameActivity);
        if (!activity) return false;

        activity.Call<void>(
            "setImmersiveMode",
            "(Z)V",
            static_cast<jboolean>(bFullScreen ? JNI_TRUE : JNI_FALSE)
        );
        return true;
    }

    JNIScope::JNIScope()
    {
        JavaVM* jvm = JNI::GetJVM();
        if (!jvm) return;

        jint status = jvm->GetEnv(reinterpret_cast<void**>(&env), JNI_VERSION_1_6);
        if (status == JNI_EDETACHED)
        {
            if (jvm->AttachCurrentThread(&env, nullptr) == JNI_OK)
            {
                attachedByScope = true;
            }
        }
    }

    JNIScope::~JNIScope()
    {
        if (attachedByScope)
        {
            if (JavaVM* jvm = JNI::GetJVM())
            {
                jvm->DetachCurrentThread();
            }
        }
    }

    void Host_Android::ProcessInputEvents()
    {
        if (!pgeWindow) return;

        android_input_buffer* inputBuffer = android_app_swap_input_buffers(androidApp);
        if (!inputBuffer) return;

        for (uint64_t i = 0; i < inputBuffer->motionEventsCount; ++i)
        {
            OnMotionEvent(&inputBuffer->motionEvents[i]);
        }
        android_app_clear_motion_events(inputBuffer);

        for (uint64_t i = 0; i < inputBuffer->keyEventsCount; ++i)
        {
            OnKeyEvent(&inputBuffer->keyEvents[i]);
        }
        android_app_clear_key_events(inputBuffer);
    }

    void Host_Android::OnMotionEvent(const GameActivityMotionEvent* event)
    {
        if (!pgeWindow || !event) return;

        const int32_t actionRaw = event->action;
        const int32_t actionMasked = actionRaw & AMOTION_EVENT_ACTION_MASK;

        const size_t pointerIndex = static_cast<size_t>(
            (actionRaw & AMOTION_EVENT_ACTION_POINTER_INDEX_MASK) >> AMOTION_EVENT_ACTION_POINTER_INDEX_SHIFT
        );
        const size_t pointerCount = event->pointerCount;

        auto fnDispatchPointer = [&](size_t pidx) {
            const auto& ptr = event->pointers[pidx];
            switch (ptr.toolType)
            {
                case AMOTION_EVENT_TOOL_TYPE_MOUSE: handleMouse(pidx, actionMasked, event); break;
                case AMOTION_EVENT_TOOL_TYPE_ERASER:
                case AMOTION_EVENT_TOOL_TYPE_STYLUS: handleStylus(pidx, actionMasked, event); break;
                case AMOTION_EVENT_TOOL_TYPE_FINGER: handleFinger(pidx, actionMasked, event); break;
                default: break;
            }
        };

        switch (actionMasked)
        {
            case AMOTION_EVENT_ACTION_DOWN:
            case AMOTION_EVENT_ACTION_UP:
            case AMOTION_EVENT_ACTION_POINTER_DOWN:
            case AMOTION_EVENT_ACTION_POINTER_UP:
            case AMOTION_EVENT_ACTION_BUTTON_PRESS:
            case AMOTION_EVENT_ACTION_BUTTON_RELEASE:
            case AMOTION_EVENT_ACTION_SCROLL:
                if (pointerIndex < pointerCount) {
                    fnDispatchPointer(pointerIndex);
                }
                break;

            case AMOTION_EVENT_ACTION_MOVE:
            case AMOTION_EVENT_ACTION_HOVER_MOVE:
            case AMOTION_EVENT_ACTION_CANCEL:
                for (size_t pidx = 0; pidx < pointerCount; ++pidx) {
                    fnDispatchPointer(pidx);
                }
                break;

            default:
                break;
        }
    }

    void Host_Android::OnKeyEvent(const GameActivityKeyEvent* event)
    {
        if (!pgeWindow || !event) return;

        const int32_t keyCode = event->keyCode;
        const int32_t action = event->action;
        const int32_t meta = event->metaState;

        auto entry = (keyCode > 0 && static_cast<size_t>(keyCode) < ANDROID_KEY_MAX)
            ? AndroidKeyMap[keyCode]
            : KeyEntry{Key::NONE, false};

        shiftOn =
            (meta & AMETA_SHIFT_ON) != 0 ||
            (meta & AMETA_SHIFT_LEFT_ON) != 0 ||
            (meta & AMETA_SHIFT_RIGHT_ON) != 0 ||
            (meta & AMETA_CAPS_LOCK_ON) != 0 ||
            entry.shiftOn;

        if (entry.key != Key::NONE)
        {
            pgeWindow->olc_OnKeyPress(Key::SHIFT, shiftOn);
            if (action == AKEY_EVENT_ACTION_DOWN)
            {
                pgeWindow->olc_OnKeyPress(entry.key, true);
            }
            else if (action == AKEY_EVENT_ACTION_UP)
            {
                pgeWindow->olc_OnKeyPress(entry.key, false);
            }
        }
    }
}

void android_main(struct android_app* app)
{
    char arg0[] = "olc::PixelGameEngine 3.0";
    char* argv[] = { arg0, nullptr };
    
    olc::host::Host_Android::androidApp = app;
    olc::host::JNI::Init(app);

    (void)main(1, argv);

    GameActivity_finish(app->activity);

    while (!app->destroyRequested) {
        int events;
        struct android_poll_source* source;

        if (ALooper_pollOnce(-1, nullptr, &events, (void**)&source) >= 0) {
            if (source) {
                source->process(app, source);
            }
        }
    }
}
//! END IMPLEMENTATION
