#ifndef SCRIPT_CTRL_DEF_H
#define SCRIPT_CTRL_DEF_H

/* An entry of the script control sheet (ScriptCtrlDef_<NAME>): something a script can tell a character to do. */
typedef struct ScriptCtrlDef {
    int pad0;
    int status; /* its bit in CharaControl's scriptBits */
} ScriptCtrlDef;

#endif /* SCRIPT_CTRL_DEF_H */
