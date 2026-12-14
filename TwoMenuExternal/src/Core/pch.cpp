#include "pch.hpp"

namespace ATL {
    struct _ATL_BASE_MODULE {
        UINT cbSize;
        HINSTANCE hInst;
        HINSTANCE hInstResource;
        BOOL bNT5orWin2k;
        DWORD dwReserved;
    };
    class CAtlBaseModule : public _ATL_BASE_MODULE {
    public:
        static bool m_bInit;
    };
    __declspec(selectany) CAtlBaseModule _AtlBaseModule;
}
