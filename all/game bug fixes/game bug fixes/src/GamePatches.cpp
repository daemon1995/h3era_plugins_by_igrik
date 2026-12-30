/////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////// ПАТЧИ ////////////////////////////////////////////////

_LHF_(Y_BeforeWog)
{
    if (_P->GetInstance(BATTLE_DLG_NAME))
        BATTLE_DLG_PLUGIN = true;

    return EXEC_DEFAULT;
}


_LHF_(Y_AftereWog)
{
    // Restore the lobby chat session check only over ERA's unconditional jump.
    const unsigned char skipChat[] = {0xE9, 0x82, 0, 0, 0, 0x90};
    if (memcmp(reinterpret_cast<const void*>(0x58B15A), skipChat, sizeof(skipChat)) == 0)
        _PI->WriteHexPatch(0x58B15A, "0F 84 81 00 00 00");

    // © daemon_n
    // фикс вылета игры при клике пкм в жертвенном алтаре на кнопку "Следующий артефакт"
    // Баг добавлен WoG - помещён указатель на мусор вместо текста
    _P->UndoAllAt(0x05641A4);

    return EXEC_DEFAULT;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////

void SetPathes(PatcherInstance *_PI)
{
    _PI->WriteLoHook(0x4EDD65, Y_BeforeWog);
    _PI->WriteLoHook(0x4EE1B4, Y_AftereWog);
}
