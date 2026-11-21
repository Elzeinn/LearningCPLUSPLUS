#pragma once

class Application {
private:
    bool m_Running = false;
    
public: 
    void Initialize();
    void Run();
    void Shutdown();
};