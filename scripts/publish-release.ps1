<#
.SYNOPSIS
  Cria a release no GitHub com o zip de dist\ (rode scripts\build.ps1 antes, na main; experimental sai da dev).

.DESCRIPTION
  Padrao que o site (khenrique99) le, tudo conferido aqui antes de publicar:
    Tag     v<versao do plugin>+ets2.<jogo>      ex.: v1.0.1+ets2.1.62.x, v1.1.0-experimental+ets2.1.62.x
            (jogo = major.minor + ".x", o ".x" e obrigatorio)
    Titulo  Trailer Sounds <versao> - ETS2 <jogo>           (travessao no lugar do hifen)
    Asset   exatamente um zip: TrailerSounds-v<versao>-ETS2-<jogo>-plugins.zip (o do scripts\build.ps1)
    Status  Atual ou Experimental, SEM escrever nada na tag/titulo/corpo (eles nunca mudam depois de publicados):
              - versao com sufixo -experimental => pre-lancamento no GitHub = Experimental
              - versao estavel (X.Y.Z)          => marcada --latest = Atual. Ao publicar a proxima estavel, o proprio
                GitHub tira o "Latest" da anterior; nao ha nada para editar na release antiga.
            O site deriva o rotulo: pre-release => Experimental; estavel mais nova do jogo => Atual; as outras => anteriores.
    Corpo   bilingue (pt-BR, linha ---, English) com "### Mudancas" e "### Changes" de 1 a 3 linhas
            (modelo em docs\release-notes-TEMPLATE.md)
  A versao do plugin vem de src\version.h e a do jogo do parametro -Game. Para a estavel, a tag ja existe na main
  (scripts\promote-to-main.ps1 -Version X.Y.Z -Game 1.62.x -Push); este script so cria a release em cima dela.
  Para experimental, a tag nasce aqui, na dev.
  Nunca renomeie nem apague tag ou asset de release publicada: quebra link e contagem de downloads.

.EXAMPLE
  ./scripts/publish-release.ps1 -Game 1.62.x -NotesFile docs\release-notes-1.0.1.md
  ./scripts/publish-release.ps1 -Game 1.62.x -Branch dev -NotesFile docs\release-notes-1.1.0-experimental.md
#>
param(
    [Parameter(Mandatory)] [string]$Game,
    [Parameter(Mandatory)] [string]$NotesFile,
    # Branch de onde sai a release (main para estavel; dev para experimental, como no Trailer Control)
    [string]$Branch = 'main'
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
Set-Location $root

if ($Game -notmatch '^\d+\.\d+\.x$') { throw "-Game deve ser major.minor + '.x' (ex.: 1.62.x): $Game" }

# Versao completa (com -experimental, se houver) vale para a tag, o titulo e o nome do zip.
$version = ([regex]::Match((Get-Content "$root\src\version.h" -Raw), 'TRAILER_SOUNDS_VERSION\s+"([^"]+)"')).Groups[1].Value
if ($version -notmatch '^\d+\.\d+\.\d+(-experimental)?$') { throw "Versao fora do padrao X.Y.Z ou X.Y.Z-experimental em src\version.h: '$version'" }
$isExperimental = $version.EndsWith('-experimental')
$tag = "v$version+ets2.$Game"
$zip = "dist\TrailerSounds-v$version-ETS2-$Game-plugins.zip"
if (-not (Test-Path $zip)) { throw "Zip nao encontrado: $zip. Rode scripts\build.ps1 -GameTag ETS2-$Game." }
if (@(Get-ChildItem dist -Filter *.zip).Count -ne 1) { throw 'dist\ deve ter exatamente um .zip (o site usa o primeiro como botao Baixar).' }
if (-not (Test-Path $NotesFile)) { throw "Notas nao encontradas: $NotesFile" }
if ((git branch --show-current) -ne $Branch) { throw "Publique a release a partir da $Branch." }
if (git status --porcelain) { throw 'Working tree com alteracoes.' }
if ($isExperimental -and $Branch -eq 'main') { throw "Versao $version e experimental: publique a partir da dev, nunca da main." }

# Corpo: os dois blocos curtos que o site extrai (titulos exatos), separados pela linha ---.
$notes = Get-Content $NotesFile -Raw -Encoding UTF8
if ($notes -match '<VERSAO>|<JOGO>') { throw 'Notas ainda com <VERSAO>/<JOGO> do modelo.' }
if ($notes -notmatch '(?m)^---\s*$') { throw 'Notas sem a linha --- entre a secao em portugues e a em ingles.' }
# (o c-cedilha vai por codigo: o PowerShell 5.1 le este .ps1 sem BOM como ANSI)
foreach ($h in @("### Mudan$([char]0x00E7)as", '### Changes')) {
    $m = [regex]::Match($notes, "(?ms)^$h[ \t]*\r?\n(.*?)(?=^#|^---|\z)")
    if (-not $m.Success) { throw "Notas sem o bloco '$h'." }
    $lines = @($m.Groups[1].Value -split '\r?\n' | Where-Object { $_.Trim() })
    if ($lines.Count -lt 1 -or $lines.Count -gt 3) { throw "O bloco '$h' deve ter de 1 a 3 linhas (tem $($lines.Count))." }
}

$dash = [char]0x2014
$title = "Trailer Sounds $version $dash ETS2 $Game"
$ghArgs = @('release', 'create', $tag, $zip, '--title', $title, '--notes-file', $NotesFile, '--target', $Branch)
if ($isExperimental) { $ghArgs += '--prerelease' } else { $ghArgs += '--latest' }
gh @ghArgs
if ($LASTEXITCODE -ne 0) { throw 'gh release create falhou' }
Write-Host "Release $tag criada ($(if ($isExperimental) { 'Experimental' } else { 'Atual' }))."
