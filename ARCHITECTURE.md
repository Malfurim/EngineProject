flowchart TB
    Entry[EntryPoint.cpp] ==> App[Application<br/><i>Main Loop & Orchestrator</i>]

    subgraph Core ["Core System"]
        Win[Window]
        DX[DirectXManager]
        Timer[TimerManager]
    end

    subgraph Managers ["Engine Managers"]
        INP[InputManager<br/><i>Keybinds & Input State</i>]
        Res[ResourceManager]
        WM[WorldManager]
        Rend[Renderer]
        UIM[UserInterface]
    end

    App ==> Core
    App ==> Managers

    %% Relationships
    INP -.->|Controls| Ctrl[IControllable]
    Res -->|Loads via| Parser[Parser]
    WM -->|Submits RenderData| Rend
    WM -->|Owns & Updates| WO[WorldObject] & Cam[Camera]
    UIM -->|Owns & Updates| UIWin[UIWindow & DebugWindow]
    UIWin -->|Contains & Renders| UIEl[UI Elements]

    subgraph Shared ["Global Utilities & Definitions (No Arrows)"]
        S1[EngineMath] ~~~ S2[Settings] ~~~ S3[Utils] ~~~ S4[Deleters]
        S5[VertexStructs] ~~~ S6[ShaderVersions] ~~~ S7[WindowStyle] ~~~ S8[FontHeight]
    end



flowchart BT
    %% Interactive & UI Tree
    subgraph UIWorld ["Interactive, UI & World Hierarchy"]
        Inter[Interactive<br/><i>Contains: Event</i>]
        GB[GraphicBase]
        UIEl[UIElement]
        Panel[UIPanel]
        Img[UIImage]
        Txt[UIText]
        Btn[UIButton]
        UIWin[UIWindow]
        Dbg[DebugWindow]
        WO[WorldObject]

        GB --> Inter
        UIEl --> GB
        Panel & Img & Txt & Btn --> UIEl
        UIWin --> GB
        Dbg --> UIWin
        WO --> Inter
    end

    %% Resource Tree
    subgraph Resources ["Resource Hierarchy"]
        ResBase[ResourceBase]
        Mesh[Mesh]
        MeshDX[MeshDX<br/><i>Skeletal / Animated</i>]
        Tex[Texture]
        Mat[Material]
        Shd[Shader]
        Fnt[Font]

        Mesh & MeshDX & Tex & Mat & Shd & Fnt --> ResBase
    end

    %% Control Interface
    subgraph Controls ["Control Interface"]
        Ctrl[IControllable]
        Cam[Camera]

        Cam -.->|Implements| Ctrl
    end