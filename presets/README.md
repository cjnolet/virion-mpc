# Default preset library

`factory.json` selects **Virus TI EDM Soundbank 2015** as the default bank and
indexes all 256 original patch names/program numbers. Both MIDI banks in
`ti-edm/` are unmodified copies from the user-supplied
`Virus_TI_EDM_Soundbank_2015.zip`; source and file checksums are recorded in the
index. Both banks contain 128 TI single-preset dumps. All framing and both
checksums of every patch have been validated.

Native playback is being implemented and remains marked `pending_validation`.
Catalog inclusion does not establish correct playback: each patch must pass
native import, required-feature checks and TI2 reference validation. The six
existing native diagnostic patches remain available for engine tests.
Firmware and reconstructed firmware data are not included.
