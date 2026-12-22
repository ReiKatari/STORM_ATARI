// Copyright (c) 2026 STORM TEAM. All rights reserved.
// Licensed under the Mozilla Public License, Version 2.0 (MPL-2.0).

using System.Text.Json;
using StormAtari.Core.Configuration;
using StormAtari.Core.Localization;
using StormAtari.Core.Native;
using StormAtari.Core.Paths;

namespace StormAtari.Core.Subsystems;

/// <summary>
/// Manages per-ROM GameShark, ActionReplay, and GameGenie cheats and pushes them into storm_atari_core.dll.
/// </summary>
public sealed class AtariCheatService
{
    private readonly List<AtariCheatEntry> _cheats = [];
    private readonly object _lock = new();

    public IReadOnlyList<AtariCheatEntry> Cheats
    {
        get
        {
            lock (_lock) return _cheats.ToList();
        }
    }

    public void LoadCheatsForRom(string romKey)
    {
        if (string.IsNullOrWhiteSpace(romKey)) return;
        string path = StormAtariPaths.GetCheatsFilePath(romKey);
        lock (_lock)
        {
            _cheats.Clear();
            if (File.Exists(path))
            {
                try
                {
                    string json = File.ReadAllText(path);
                    var items = JsonSerializer.Deserialize(json, AtariJsonContext.Default.ListAtariCheatEntry);
                    if (items != null) _cheats.AddRange(items);
                }
                catch
                {
                }
            }
        }
    }

    public void SaveCheatsForRom(string romKey)
    {
        if (string.IsNullOrWhiteSpace(romKey)) return;
        try
        {
            Directory.CreateDirectory(StormAtariPaths.CheatsDirectory);
            string path = StormAtariPaths.GetCheatsFilePath(romKey);
            lock (_lock)
            {
                string json = JsonSerializer.Serialize(_cheats, AtariJsonContext.Default.ListAtariCheatEntry);
                File.WriteAllText(path, json);
            }
        }
        catch
        {
        }
    }

    public void AddCheat(AtariCheatEntry entry, string romKey)
    {
        lock (_lock) _cheats.Add(entry);
        SaveCheatsForRom(romKey);
    }

    public void ToggleCheat(int index, string romKey)
    {
        lock (_lock)
        {
            if (index >= 0 && index < _cheats.Count)
            {
                _cheats[index].Enabled = !_cheats[index].Enabled;
            }
        }
        SaveCheatsForRom(romKey);
    }

    public void RemoveCheat(int index, string romKey)
    {
        lock (_lock)
        {
            if (index >= 0 && index < _cheats.Count)
            {
                _cheats.RemoveAt(index);
            }
        }
        SaveCheatsForRom(romKey);
    }

    public void ApplyToNative(nint nativeCtx, bool cheatsAllowed = true)
    {
        if (nativeCtx == nint.Zero || !NativeCoreBindings.IsAvailable) return;

        NativeCoreBindings.storm_atari_cheats_clear(nativeCtx);
        if (!cheatsAllowed) return;

        List<AtariCheatEntry> snapshot;
        lock (_lock) snapshot = _cheats.Where(c => c.Enabled).ToList();

        foreach (var cheat in snapshot)
        {
            if (!string.IsNullOrWhiteSpace(cheat.Code))
            {
                string cname = string.IsNullOrWhiteSpace(cheat.Name) ? AtariLoc.T("CheatDefaultName") : cheat.Name;
                foreach (var line in cheat.Code.Split(new[] { '\r', '\n' }, StringSplitOptions.RemoveEmptyEntries | StringSplitOptions.TrimEntries))
                {
                    NativeCoreBindings.storm_atari_cheat_add(nativeCtx, cname, line, 1);
                }
            }
        }
    }
}
