//! Publish an edit only after the complete new content has reached the file.
//! The comparison detects ordinary concurrent edits, not a filesystem CAS.
use std::{
    fs,
    io::{self, Write},
    path::Path,
};

pub fn replace(path: &Path, expected: Option<&[u8]>, data: &[u8]) -> io::Result<()> {
    let target = if expected.is_some() {
        path.canonicalize()?
    } else {
        path.to_owned()
    };
    let parent = target
        .parent()
        .filter(|p| !p.as_os_str().is_empty())
        .unwrap_or(Path::new("."));
    let permissions = if expected.is_some() {
        let original = fs::OpenOptions::new().write(true).open(&target)?;
        let metadata = original.metadata()?;
        if !metadata.is_file() || metadata.permissions().readonly() {
            return Err(io::Error::other("edição exige arquivo regular gravável"));
        }
        #[cfg(unix)]
        {
            use std::os::unix::fs::MetadataExt;
            if metadata.nlink() > 1 {
                return Err(io::Error::other(
                    "arquivo com links físicos, edição atômica recusada",
                ));
            }
        }
        Some(metadata.permissions())
    } else {
        None
    };
    let mut temp = tempfile::NamedTempFile::new_in(parent)?;
    temp.write_all(data)?;
    if let Some(mode) = permissions {
        temp.as_file().set_permissions(mode)?;
    }
    temp.as_file().sync_all()?;
    if let Some(before) = expected {
        if fs::read(&target)? != before || path.canonicalize()? != target {
            return Err(io::Error::other("arquivo alterado durante a edição"));
        }
        temp.persist(&target)?;
    } else {
        temp.persist_noclobber(&target)?;
    }
    Ok(())
}
