# Joue automatiquement chaque partie de tests/solution*.txt et vérifie qu'elle se termine par la victoire.
# Utilisation (depuis le dossier du jeu, après avoir compilé) :
#   Windows      : powershell -File tests\tester.ps1
#   Linux ou Mac : pwsh tests/tester.ps1
$racine = Split-Path $PSScriptRoot -Parent
$jeu = [IO.Path]::Combine($racine, "build", "TextAdventure")
if (Test-Path "$jeu.exe") { $jeu = "$jeu.exe" } # Windows
if (-not (Test-Path $jeu)) { Write-Host "Compilez d'abord le jeu (Ctrl+Maj+B dans VS Code, ou make)."; exit 1 }

$echecs = 0
foreach ($partie in Get-ChildItem (Join-Path $PSScriptRoot "solution*.txt")) {
    $sortie = [IO.Path]::GetTempFileName()
    $p = Start-Process $jeu -RedirectStandardInput $partie.FullName -RedirectStandardOutput $sortie -NoNewWindow -PassThru
    $termine = $p.WaitForExit(20000)
    if ($termine) { $p.WaitForExit() } # attend aussi que toute la sortie du jeu soit écrite dans le fichier (nécessaire sous Linux et Mac)
    if (-not $termine) { $p.Kill(); $resultat = "ÉCHEC (bloqué)" }
    elseif (Select-String -Path $sortie -Pattern "Vous avez gagné" -Encoding UTF8 -Quiet) { $resultat = "OK" }
    else { $resultat = "ÉCHEC (pas de victoire)" }
    Write-Host ("{0,-35} {1}" -f $partie.Name, $resultat)
    if ($resultat -ne "OK") {
        $echecs++
        Write-Host "  Fin de la partie :"
        Get-Content $sortie -Encoding UTF8 -Tail 15 | ForEach-Object { Write-Host "  | $_" }
    }
    Remove-Item $sortie
}
exit $echecs
