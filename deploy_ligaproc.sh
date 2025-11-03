#!/bin/sh

# Переделать changelog , ведя хронологию (историю изменений) добавляя из предыдущих changelog файлов
# В конце скрипта доделать проверку

PROJECT_NAME='ligaproc'

#example D:\Qt\Qt5.11.3\Tools\mingw530_32\bin
PATH_GCC="D:\Qt\Qt5.11.3\Tools\mingw530_32\bin"

#example D:\Qt\Qt5.11.3\5.11.3\mingw53_32\bin
PATH_GCC_LIB="D:\Qt\Qt5.11.3\5.11.3\mingw53_32\bin"

#WORK_DIR="D:\PROJECTS\ligaproc_project"
WORK_DIR="D:\PROJECTS\ligaproc-github"
#Сборка должна производиться в папку release рабочей директории

#example Z:\!Производственная\ПО\2. ЛИГА
#SERVER_DIR="D:\PROJECTS\server_folder\!Производственная\ПО\2.ЛИГА"
SERVER_DIR="Z:\!Производственная\ПО\2. ЛИГА"

DATA_LIGA="D:\PROJECTS\static_data\ligaproc\."
DISTRIB_FOLDER="Обрабатывающая программа"

RESULT=$(expr index "$PATH_GCC" :)
if [ $RESULT -eq 2 ]
then
	PATH_GCC="$(echo "$PATH_GCC"| cut --complement -b '2')"
    PATH_GCC="/$(sed -e 's#^J:##' -e 's#\\#/#g' <<< "$PATH_GCC")"
fi

RESULT=$(expr index "$PATH_GCC_LIB" :)
if [ $RESULT -eq 2 ]
then
	PATH_GCC_LIB="$(echo "$PATH_GCC_LIB"| cut --complement -b '2')"
    PATH_GCC_LIB="/$(sed -e 's#^J:##' -e 's#\\#/#g' <<< "$PATH_GCC_LIB")"
fi

RESULT=$(expr index "$WORK_DIR" :)
if [ $RESULT -eq 2 ]
then
	WORK_DIR="$(echo "$WORK_DIR"| cut --complement -b '2')"
    WORK_DIR="/$(sed -e 's#^J:##' -e 's#\\#/#g' <<< "$WORK_DIR")"
fi

RESULT=$(expr index "$SERVER_DIR" :)
if [ $RESULT -eq 2 ]
then
	SERVER_DIR="$(echo "$SERVER_DIR"| cut --complement -b '2')"
    SERVER_DIR="/$(sed -e 's#^J:##' -e 's#\\#/#g' <<< "$SERVER_DIR")"
fi

RESULT=$(expr index "$DATA_LIGA" :)
if [ $RESULT -eq 2 ]
then
	DATA_LIGA="$(echo "$DATA_LIGA"| cut --complement -b '2')"
    DATA_LIGA="/$(sed -e 's#^J:##' -e 's#\\#/#g' <<< "$DATA_LIGA")"
fi

echo "PROJECT_NAME=$PROJECT_NAME"
echo "PATH_GCC=$PATH_GCC"
echo "PATH_GCC_LIB=$PATH_GCC_LIB"
echo "WORK_DIR=$WORK_DIR"
echo "SERVER_DIR=$SERVER_DIR"
echo "DISTRIB_FOLDER=$DISTRIB_FOLDER"
echo "DATA_LIGA=$DATA_LIGA"

src_dir="$WORK_DIR/$PROJECT_NAME"
build_dir="$WORK_DIR/release"
zip='/c/Program Files/7-Zip/7z.exe'
deployqt="windeployqt.exe"



current_date=$(date +%Y.%m.%d)
current_revision=$(git --git-dir="$src_dir/.git" rev-list HEAD --count)
app_version_major=0.1
app_version_minor=$current_revision
app_name='LIGAPROC'
app_fullname_install="$app_name-$current_date-v$app_version_major-rev$app_version_minor-FULL"
echo "APP_FULLNAME=$app_fullname_install"
app_fullname_update="$app_name-$current_date-v$app_version_major-rev$app_version_minor-UPD"
echo "APP_FULLNAME_UPDATE=$app_fullname_update"



PATH="$PATH_GCC_LIB:$PATH_GCC:$PATH"

echo "---------------------------------------------------"
echo "PATH=$PATH"
echo "---------------------------------------------------"

cd "$SERVER_DIR"
target_dir="$SERVER_DIR/$DISTRIB_FOLDER"

if [ ! -d "$target_dir" ]
then
	echo "Дирректория \"$target_dir\" не найдена, создать папку?"
	while true; do
		read -p "yes/no y/n " yn
		case $yn in
			[Yy]* ) mkdir "$DISTRIB_FOLDER"  ; break;;
			[Nn]* ) echo "exiting...";  exit;;
			* ) echo "Please answer [yes|y] or [no|n].";;
		esac
	done
fi

cd "$target_dir"

entry_dir="$current_date"
mkdir -p "$entry_dir"/{$app_fullname_install,$app_fullname_update}
cd "$entry_dir/$app_fullname_install"


echo 'Writing changelog...'
changelog_file='changelog.txt'
echo "$app_name последние изменения (ревизия $current_revision)" > "$changelog_file"
echo "$(git --git-dir="$src_dir/.git" log -1 --pretty=%B)" >> "$changelog_file"
cp -p ./$changelog_file ../$app_fullname_update
cd ..



echo 'Copying main application...'
cp -p "$build_dir/$app_name/$app_name.exe" "$app_fullname_install/$app_name.exe"
cp -p "$build_dir/$app_name/$app_name.exe" "$app_fullname_update/$app_name.exe"

echo 'Copying DataManager plugin...'
cp -p "$build_dir/$app_name/DataManager.dll" "$app_fullname_install/DataManager.dll"
cp -p "$build_dir/$app_name/DataManager.dll" "$app_fullname_update/DataManager.dll"
cp -p "$build_dir/$app_name/DataManager.dll" "$SERVER_DIR/Плагины/DataManager/DataManager.dll"
cp -p "$build_dir/$app_name/DataManager.dll" "$SERVER_DIR/Плагины/DataManager.dll"

echo 'Copying ReportTemplateEdit plugin...'
cp -p "$build_dir/$app_name/ReportTemplateEdit.exe" "$app_fullname_install/ReportTemplateEdit.exe"
cp -p "$build_dir/$app_name/ReportTemplateEdit.exe" "$app_fullname_update/ReportTemplateEdit.exe"
cp -p "$build_dir/$app_name/ReportTemplateEdit.exe" "$SERVER_DIR/Плагины/ReportTemplateEdit.exe"

echo 'Copying ProbaSelect plugin...'
cp -p "$build_dir/$app_name/ProbaSelect.dll" "$app_fullname_install/ProbaSelect.dll"
cp -p "$build_dir/$app_name/ProbaSelect.dll" "$app_fullname_update/ProbaSelect.dll"
cp -p "$build_dir/$app_name/ProbaSelect.dll" "$SERVER_DIR/Плагины/ProbaSelect.dll"

echo 'Copying DBUpdater plugin...'
cp -p "$build_dir/$app_name/DBUpdater.dll" "$app_fullname_install/DBUpdater.dll"
cp -p "$build_dir/$app_name/DBUpdater.dll" "$app_fullname_update/DBUpdater.dll"
cp -p "$build_dir/$app_name/DBUpdater.dll" "$SERVER_DIR/Плагины/DBUpdater.dll"

cp -rp "$DATA_LIGA"	"$app_fullname_install/."
cp -rp "$DATA_LIGA" "$SERVER_DIR/Плагины/DataManager/."

cd "$app_fullname_install"

$deployqt --release "$app_name.exe" > /dev/null
$deployqt --release "DataManager.dll"  > /dev/null
$deployqt --release "ReportTemplateEdit.exe" > /dev/null
$deployqt --release "ProbaSelect.dll" > /dev/null
$deployqt --release "DBUpdater.dll" > /dev/null

# Жесткое копирование, если в PATH появились лишние пути
#echo 'Copying libgcc libstdc++ libwinpthread-1'
#cp -pf $PATH_GCC_LIB/libgcc* .
#cp -pf $PATH_GCC_LIB/libstdc++* .
#cp -pf $PATH_GCC_LIB/libwinpthread* .

echo "$(ls -l lib*)"

cd ../..

old_arch_update=$(ls *UPD*.zip)
old_arch_full=$(ls *FULL*.zip)


echo "old_arch_full=$old_arch_full"
echo "old_arch_update=$old_arch_update"
echo "app_fullname_install=$app_fullname_install.zip"

if [ "$old_arch_full" == "$app_fullname_install.zip" ] 
then
	echo "files already exists"
	mv "$old_arch_full" "old-$old_arch_full"
	old_arch_full="old-$old_arch_full"
	mv "$old_arch_update" "old-$old_arch_update"
	old_arch_update="old-$old_arch_update"
fi

echo 'Creating update archive...'
"$zip" a -y -mx9 -tzip "./$app_fullname_update.zip" "./$entry_dir/$app_fullname_update" > /dev/null

echo 'Creating full archive...'
"$zip" a -y -mx9 -tzip "./$app_fullname_install.zip" "./$entry_dir/$app_fullname_install" > /dev/null

mv "$old_arch_full" "./!Архив_ранних_версий"
rm -Rf "./!CD-version"
mv "$entry_dir/$app_fullname_install" "!CD-version"
rm -Rf $entry_dir
rm -f $old_arch_update

read -p 'Finished! Press any key to exit...' -n1 -s



