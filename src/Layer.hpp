#pragma once
#include <any>
    class Layer
    {
    public:
        virtual ~Layer() = default;
        virtual void OnBeforeCreate();
        virtual void OnDestroy();
        virtual void OnAfterDestroy();
        virtual void OnEnable();
        virtual void OnDisable();
        virtual void OnCreate() = 0;
        virtual void OnUpdate(float fDeltaTime) = 0;
        virtual void OnDraw() = 0;
        bool IsEnabled() const;
        int& GetStatus();
        std::any& GetData();
        void Enable();
        void Disable();
    protected:
        bool m_Enabled = true;
        int m_Status = 0;
        std::any m_Data;
        Layer() = default;
    };
