# DIOE.004 StateDB prototype
Single-process, single-thread caller contract; exclusive advisory file lock. Append-only WAL with little-endian lengths, CRC32, fsync before in-memory update, replay on reopen. Each put is a single record; no multi-key transactions. Corrupt or incomplete records fail closed without truncation. Failed writes poison the instance; reopen may reveal a record whose acknowledgement failed.
CRC is accidental-corruption detection, not authentication. Use a private trusted directory. Directory entry durability on initial creation is not guaranteed (parent directory fsync not implemented). No compaction, bounded total storage, snapshot, automatic tail repair, crash injection or distributed replication. Not a production database.
Build with CMake and run CTest.
