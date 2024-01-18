#!/usr/bin/bash

INFILE=$(realpath $1)
OUTFILE=$(realpath $2)

echo "INFILE: ${INFILE}"
echo "OUTFILE: ${OUTFILE}"

INPATH="$(dirname -- ${INFILE})"
echo "INPATH: ${INPATH}"

ARR_NAME="$(echo $INPATH | tr \/ _)_help_txt"
LEN_NAME="${ARR_NAME}_help_txt_len"

NEW_ARR_NAME="help"
NEW_LEN_NAME="help_len"

xxd -i ${INFILE} ${OUTFILE}

echo "Replacing ${ARR_NAME} with ${NEW_ARR_NAME}"
sed -i -e "s/${ARR_NAME}/${NEW_ARR_NAME}/g" ${OUTFILE}

echo "Replacing ${LEN_NAME} with ${NEW_LEN_NAME}"
sed -i -e "s/${LEN_NAME}/${NEW_LEN_NAME}/g" ${OUTFILE}
