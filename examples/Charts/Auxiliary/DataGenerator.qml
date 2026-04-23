// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

import QtQuick
import './seedrandom.js' as Seed

// TODO: Relative Strength Index

Timer {
    running: false
    interval: 500
    repeat: true

    readonly property real percentDeviation: 0.05
    readonly property int maxCount: 7 //30
    readonly property int maxCountGenerator: 12
    readonly property int msPerMinute: 60000
    readonly property int msPerHour: 60000 * 60
    readonly property color upColor: '#8811a850'
    readonly property color downColor: '#88f02213'
    readonly property real defaultStartPrice: 120.0
    readonly property int defaultStartVolume: 2000
    property int counter: 0
    property var ohlcMapper: null
    property var colorMapper: null
    property var prng: null

    signal simulatedCandleBeforeAdd()
    signal simulatedCandleAfterAdd()

    function simpleMovingAverage(data, period) {
        const length = data.length;
        const averages = [];
        if (length < period)
            return averages;
        const field = data[0].close != undefined ? 'close' : 'value';
        for (let i = period - 1; i < length; i++) {
            let accumulator = 0;
            const dateTime = data[i].dateTime;
            for (let j = 0; j < period; j++)
                accumulator += data[i - j][field];
            averages.push({ dateTime: dateTime, value: accumulator / period });
        }
        return averages;
    }

    function exponentialMovingAverage(data, period) {
        const ohlcSize = data.length;
        const averages = [];
        if (ohlcSize < period)
            return averages;
        const field = data[0].close != undefined ? 'close' : 'value';
        const smoothingFactor = 2 / (period + 1);
        let accumulator = 0;
        for (let i = 0; i < period; i++)
            accumulator += data[i][field];
        let dateTime = data[period - 1].dateTime;
        averages.push({dateTime: dateTime, value: accumulator / period});
        for (let i = period; i < ohlcSize; i++) {
            dateTime = data[i].dateTime;
            const value = data[i][field];
            const previousEma = averages[i - period].value;
            const currentEma = (value - previousEma) * smoothingFactor + previousEma;
            averages.push({dateTime: dateTime, value: currentEma});
        }
        return averages;
    }

    function stochastic(data) {
        const period = 14,
            kPeriod = 3,
            dPeriod = 4;

        const minSize = period + Math.max(kPeriod, dPeriod);
        if (data.size < minSize)
            return {kData: [], dData: []};

        const kRawData = [];
        for (let i = period - 1; i < data.length; i++) {
            const dateTime = data[i].dateTime;
            let max = -Infinity;
            let min = Infinity;
            for (let j = 0; j < period; j++) {
                max = Math.max(min, data[i - j].high);
                min = Math.min(min, data[i - j].low);
            }
            const close = data[i].close;
            const k = (close - min) / (max - min) * 100;
            kRawData.push({dateTime: dateTime, value: k});
        }
        const kData = simpleMovingAverage(kRawData, kPeriod);
        const dData = simpleMovingAverage(kData, dPeriod);
        return {kData: kData, dData:dData};
    }

    function macd(data) {
        const slowPeriod = 26,
            fastPeriod = 12,
            signalPeriod = 9;
        const upColor1 = '#18c446',
            upColor2 = '#88cf82',
            downColor1 = '#f02443',
            downColor2 = '#f77e91';

        const minSize = slowPeriod + signalPeriod - (fastPeriod - signalPeriod) + 1;
        if (data.size < minSize)
            return { macdData: [], signalData: [], histogramData: []};

        const emaSlow = exponentialMovingAverage(data, slowPeriod);
        const emaFast = exponentialMovingAverage(data, fastPeriod);
        let offset = slowPeriod - fastPeriod;
        const macdData = [];
        for (let i = 0; i < emaSlow.length; i++) {
            macdData.push({
                dateTime: emaSlow[i].dateTime,
                value: emaFast[i + offset].value - emaSlow[i].value,
            });
        }
        const signalData = exponentialMovingAverage(macdData, signalPeriod);
        offset = signalPeriod - 1;
        const histogramData = [];
        for (let i = 0; i < signalData.length; i++) {
            const barValue = (macdData[i + offset].value - signalData[i].value) * 2;
            let barColor;
            if (i == 0) {
                barColor = barValue > 0 ? upColor1 : downColor1;
            } else {
                const barValue0 = histogramData[i - 1].value;
                barColor = barValue > 0 ? barValue0 < barValue ? upColor1 : upColor2
                    : barValue0 > barValue ? downColor1 : downColor2;
            }
            histogramData.push({
                dateTime: signalData[i].dateTime,
                value: barValue,
                color: barColor,
            });
        }
        return { macdData: macdData, signalData: signalData, histogramData: histogramData};
    }

    function generatePositiveValue(value, percDev) {
        value = Math.max(1, value);
        percDev = percDev ? percDev : percentDeviation;
        const deviation = value * percDev * 100;
        return value - deviation / 200
            + Math.round(prng() * deviation) / 100;
    }

    function generateValue(value, percDev) {
        percDev = percDev ? percDev : percentDeviation;
        const deviation = (prng() - 0.5) * percDev * 100;
        return value + deviation;
    }

    function substractInterval(dateTime, interval, num) {
        return new Date(dateTime.getTime() - num * interval);
    }

    function substractMinutes(dateTime, num) {
        return substractInterval(dateTime, msPerMinute, num);
    }

    function addMinutes(dateTime, num) {
        return new Date(dateTime.getTime() + num * msPerMinute);
    }

    function generateCandlesForward(startDate, interval, num, startPrice, seed) {
        prng = new Math.seedrandom(seed);
        let dateTime = startDate;
        let open = startPrice;
        let high = open;
        let low = open;
        let close = open;
        const startVolume = open * 10;
        let volume = startVolume;
        let barColor = null;
        const candleData = [];
        const volumeData = [];
        for (let i = 0; i < num; i++) {
            for (let j = 0; j < maxCountGenerator; j++) {
                let newClose = generatePositiveValue(close);
                if (newClose < startPrice / 1.5)
                    newClose = generatePositiveValue(startPrice);
                if (newClose > high)
                    high = newClose;
                if (newClose < low)
                    low = newClose;
                close = newClose;
                volume = generatePositiveValue(volume, 0.5);
                if (volume < startVolume / 10)
                    volume = startVolume;
                barColor = close > open ? upColor : downColor;
            }
            candleData.push(
                {dateTime: dateTime, open: open, high: high, low: low, close: close});
            volumeData.push(
                {dateTime: dateTime, value: volume, color: barColor});
            open = close;
            high = close;
            low = close;
            dateTime = new Date(dateTime.getTime() + interval);
        }
        return {candleData: candleData, volumeData: volumeData};
    }

    function generateCandlesBackward(endDate, interval, num, startPrice, seed) {
        return generateCandlesForward(
            substractInterval(endDate, interval, num), interval, num, startPrice, seed);
    }

    function generateColorsForward(startDate, interval, num, startValue, seed) {
        prng = new Math.seedrandom(seed);
        let dateTime = startDate;
        let value = startValue;
        const colorData = [];
        for (let i = 0; i < num; i++) {
            for (let j = 0; j < maxCountGenerator; j++) {
                let newValue = generateValue(value);
                value = newValue;
            }
            const r = prng();
            const g = prng();
            const b = prng();
            const color = Qt.rgba(r, g, b, 1);
            colorData.push({dateTime: dateTime, value: value, color: color});
            dateTime = new Date(dateTime.getTime() + interval);
        }
        return colorData;
    }

    function generateColorsBackward(endDate, interval, num, startValue, seed) {
        return generateColorsForward(
            substractInterval(endDate, interval, num), interval, num, startValue, seed);
    }

    function startSimulation(candleMapper, volumeMapper) {
        ohlcMapper = candleMapper;
        colorMapper = volumeMapper;
        start();
    }

    function stopSimulation() {
        stop();
    }

    function addCandleAndVolume(close, volume, barColor, dateTime) {
        dateTime = addMinutes(dateTime, 1);
        ohlcMapper.model.appendNamedRowData([{
            dateTime: dateTime,
            open: close,
            high: close,
            low: close,
            close: close,
        }]);
        colorMapper.model.appendNamedRowData([{
            dateTime: dateTime,
            value: volume,
            color: barColor,
        }]);
    }

    onTriggered: () => {
        if (!ohlcMapper || !colorMapper)
            return;
        let ohlcRow = ohlcMapper.size() - 1;
        if (ohlcRow < 0) {
            prng = new Math.seedrandom('simula');
            addCandleAndVolume(
                defaultStartPrice,
                defaultStartVolume,
                upColor,
                new Date(),
            );
            ohlcRow = 0;
        }
        const open = ohlcMapper.open(ohlcRow),
            close = ohlcMapper.close(ohlcRow),
            high = ohlcMapper.high(ohlcRow),
            low = ohlcMapper.low(ohlcRow);
        const colorRow = colorMapper.size() - 1,
            volume = colorMapper.value(colorRow),
            newClose = generatePositiveValue(close),
            newVolume = generatePositiveValue(volume, 0.15);
        if (newClose > high)
            ohlcMapper.model.setData(ohlcRow, 'high', newClose);
        if (newClose < low)
            ohlcMapper.model.setData(ohlcRow, 'low', newClose);
        ohlcMapper.model.setData(ohlcRow, 'close', newClose);
        const barColor = newClose > open ? upColor : downColor;
        colorMapper.model.setData(colorRow, 'color', barColor);
        colorMapper.model.setData(colorRow, 'value', newVolume);
        counter++;
        if (counter >= maxCount) {
            const dateTime = ohlcMapper.dateTime(ohlcRow);
            simulatedCandleBeforeAdd();
            addCandleAndVolume(newClose, newVolume, barColor, dateTime);
            simulatedCandleAfterAdd();
            counter = 0;
        }
    }
}


