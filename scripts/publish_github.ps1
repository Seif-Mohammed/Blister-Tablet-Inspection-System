param(
    [string]$Repository = "Blister-Tablet-Inspection-System",
    [string]$Owner = "Seif-Mohammed"
)

$ErrorActionPreference = "Stop"

if (-not (Get-Command gh -ErrorAction SilentlyContinue)) {
    throw "GitHub CLI (gh) is not installed. Install it from https://cli.github.com/ and retry."
}

gh auth status
if ($LASTEXITCODE -ne 0) {
    throw "Sign in first with: gh auth login"
}

git init
git add .
git commit -m "Initial blister tablet inspection system"

gh repo create "$Owner/$Repository" --public --source . --remote origin --push
if ($LASTEXITCODE -ne 0) {
    throw "GitHub repository creation or push failed. Check the error above and whether the repository already exists."
}

Write-Host "Published: https://github.com/$Owner/$Repository"
