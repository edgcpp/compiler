/* Created on 09/21/11. */
/* GNATS entry EDGcpfe/12232. */
//options_all:--cppcli
//type:fp
using namespace System;
public  enum class FileOperationFlags
{
    Default                   = 0,
    ProgressUI                = 0x0004,
    ConfirmMakeDirectory      = 0x0200,
    ConfirmationUI            = 0x0010,
    ShowErrorUI               = 0x0400,

    ShowUI                    = FileOperationFlags::ProgressUI | FileOperationFlags::ConfirmationUI | FileOperationFlags::ShowErrorUI,

    RenameOnCollision         = 0x0008,
    NoCopySecurityAttributes  = 0x0800,

    AllowUndo                 = 0x0040,

};

