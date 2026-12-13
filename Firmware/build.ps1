$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
$gcc=(Get-ChildItem 'C:/ST/*/*/plugins/*gnu-tools*/tools/bin/arm-none-eabi-gcc.exe' | Select-Object -First 1).FullName
foreach($name in 'sensor','loopback'){
    $args2=if($name -eq 'loopback'){'-DLOOPBACK'}else{'-DSENSOR'}
    & $gcc -mcpu=cortex-m3 -mthumb -Os -Wall -Wextra -Werror -ffunction-sections -fdata-sections -nostdlib '-Tmem.ld' '-Wl,--gc-sections' $args2 startup.c io.c bus.c demo.c -lgcc -o "$name.elf"
    if($LASTEXITCODE){throw 'compile failed'}
    & ($gcc.Replace('gcc.exe','objcopy.exe')) -O ihex "$name.elf" "$name.hex"
    if($LASTEXITCODE){throw 'objcopy failed'}
    & ($gcc.Replace('gcc.exe','size.exe')) "$name.elf"
}
